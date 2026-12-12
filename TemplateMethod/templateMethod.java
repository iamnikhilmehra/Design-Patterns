/*
Template Method (Behavioral)

The base class defines the SKELETON of an algorithm in one method (the template
method) and lets subclasses fill in some steps. The order of steps is fixed;
only the step implementations change.

Use when: several workflows share the same steps but differ in details:
ETL pipelines (extract -> transform -> load), report generation, payment flows
(validate -> debit -> notify), game turns, test setup/teardown.
Real Java example: AbstractList (you implement get/size, it gives you the rest).

   DataPipeline.run()    <- template method, final
       extract()         <- abstract, each source implements it
       transform()       <- abstract
       validate()        <- hook: default implementation, override if needed
       load()            <- common for everyone

Template Method vs Strategy: Template Method uses INHERITANCE and varies PARTS
of one algorithm. Strategy uses COMPOSITION and swaps the WHOLE algorithm.
*/

import java.util.*;

abstract class DataPipeline {

    // template method: final, so subclasses can't change the order
    public final void run() {
        System.out.println("== " + sourceName() + " pipeline ==");
        List<String> rows = extract();
        rows = transform(rows);
        if (!validate(rows)) {
            System.out.println("Validation failed, aborting load");
            return;
        }
        load(rows);
    }

    protected abstract String sourceName();
    protected abstract List<String> extract();
    protected abstract List<String> transform(List<String> rows);

    // hook: optional override
    protected boolean validate(List<String> rows) {
        return !rows.isEmpty();
    }

    // shared step
    private void load(List<String> rows) {
        System.out.println("Loading " + rows.size() + " rows into warehouse:");
        for (String row : rows) System.out.println("  " + row);
    }
}

class CsvPipeline extends DataPipeline {
    @Override
    protected String sourceName() { return "CSV"; }

    @Override
    protected List<String> extract() {
        System.out.println("Reading orders.csv");
        return List.of("101,kindle,9999", "102,echo,4499");
    }

    @Override
    protected List<String> transform(List<String> rows) {
        System.out.println("Converting commas to pipes");
        List<String> out = new ArrayList<>();
        for (String row : rows) out.add(row.replace(',', '|'));
        return out;
    }
}

class ApiPipeline extends DataPipeline {
    @Override
    protected String sourceName() { return "API"; }

    @Override
    protected List<String> extract() {
        System.out.println("Calling GET /orders");
        return List.of("{id:201,item:fire tv}", ""); // one bad empty record
    }

    @Override
    protected List<String> transform(List<String> rows) {
        System.out.println("Flattening JSON");
        List<String> out = new ArrayList<>();
        for (String row : rows) {
            out.add(row.isEmpty() ? row : row.substring(1, row.length() - 1));
        }
        return out;
    }

    // overriding the hook: reject empty records too
    @Override
    protected boolean validate(List<String> rows) {
        for (String row : rows) {
            if (row.isEmpty()) return false;
        }
        return !rows.isEmpty();
    }
}

class Main {
    public static void main(String[] args) {
        new CsvPipeline().run();
        System.out.println();
        new ApiPipeline().run(); // fails validation
    }
}
