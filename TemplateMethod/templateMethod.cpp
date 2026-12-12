/*
Template Method (Behavioral)

The base class defines the SKELETON of an algorithm in one method (the template
method) and lets subclasses fill in some steps. The order of steps is fixed;
only the step implementations change.

Use when: several workflows share the same steps but differ in details:
ETL pipelines (extract -> transform -> load), report generation, payment flows
(validate -> debit -> notify), game turns, test setup/teardown.

   DataPipeline::run()   <- template method, not overridable
       extract()         <- abstract, each source implements it
       transform()       <- abstract
       validate()        <- hook: default implementation, override if needed
       load()            <- common for everyone

Template Method vs Strategy: Template Method uses INHERITANCE and varies PARTS
of one algorithm. Strategy uses COMPOSITION and swaps the WHOLE algorithm.
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class DataPipeline {
public:
    // template method: not virtual, so subclasses can't change the order
    void run() {
        cout << "== " << sourceName() << " pipeline ==" << endl;
        vector<string> rows = extract();
        rows = transform(rows);
        if (!validate(rows)) {
            cout << "Validation failed, aborting load" << endl;
            return;
        }
        load(rows);
    }

    virtual ~DataPipeline() = default;

protected:
    virtual string sourceName() = 0;
    virtual vector<string> extract() = 0;
    virtual vector<string> transform(vector<string> rows) = 0;

    // hook: optional override
    virtual bool validate(const vector<string>& rows) {
        return !rows.empty();
    }

    // shared step
    void load(const vector<string>& rows) {
        cout << "Loading " << rows.size() << " rows into warehouse:" << endl;
        for (const string& row : rows) cout << "  " << row << endl;
    }
};

class CsvPipeline : public DataPipeline {
protected:
    string sourceName() override { return "CSV"; }

    vector<string> extract() override {
        cout << "Reading orders.csv" << endl;
        return {"101,kindle,9999", "102,echo,4499"};
    }

    vector<string> transform(vector<string> rows) override {
        cout << "Converting commas to pipes" << endl;
        for (string& row : rows) {
            for (char& c : row) if (c == ',') c = '|';
        }
        return rows;
    }
};

class ApiPipeline : public DataPipeline {
protected:
    string sourceName() override { return "API"; }

    vector<string> extract() override {
        cout << "Calling GET /orders" << endl;
        return {"{id:201,item:fire tv}", ""}; // one bad empty record
    }

    vector<string> transform(vector<string> rows) override {
        cout << "Flattening JSON" << endl;
        vector<string> out;
        for (const string& row : rows) {
            out.push_back(row.empty() ? row : row.substr(1, row.size() - 2));
        }
        return out;
    }

    // overriding the hook: reject empty records too
    bool validate(const vector<string>& rows) override {
        for (const string& row : rows) {
            if (row.empty()) return false;
        }
        return !rows.empty();
    }
};

int main() {
    CsvPipeline csv;
    ApiPipeline api;

    csv.run();
    cout << endl;
    api.run(); // fails validation

    return 0;
}
