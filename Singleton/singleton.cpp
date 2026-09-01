#include <iostream>
using namespace std;

class JudgeAnalytics {
private:
    JudgeAnalytics() {}

public:
    static JudgeAnalytics* getInstance() {

        static JudgeAnalytics* instance = new JudgeAnalytics();

        return instance;
    }
};

int main() {

    JudgeAnalytics* j1 = JudgeAnalytics::getInstance();

    JudgeAnalytics* j2 = JudgeAnalytics::getInstance();

    cout << (j1 == j2) << endl;

    return 0;
}
