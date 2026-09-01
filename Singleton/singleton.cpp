//1. Eager Initialization (Thread-safe)
#include <iostream>
using namespace std;

class JudgeAnalytics {
private:
    static JudgeAnalytics instance;

    JudgeAnalytics() {}

public:

    static JudgeAnalytics& getInstance() {
        return instance;
    }
};

// Object created before main()
JudgeAnalytics JudgeAnalytics::instance;

int main() {

    JudgeAnalytics& j1 = JudgeAnalytics::getInstance();
    JudgeAnalytics& j2 = JudgeAnalytics::getInstance();

    cout << (&j1 == &j2) << endl;
}


//2. Lazy Initialization (Not Thread-safe)
#include <iostream>
using namespace std;

class JudgeAnalytics {
private:
    static JudgeAnalytics* instance;
    JudgeAnalytics() {}

public:
    static JudgeAnalytics* getInstance() {
        if(instance == nullptr)
        instance = new JudgeAnalytics();

        return instance;
    }
};

JudgeAnalytics* JudgeAnalytics::instance = nullptr;

int main() {

    JudgeAnalytics* j1 = JudgeAnalytics::getInstance();

    JudgeAnalytics* j2 = JudgeAnalytics::getInstance();

    cout << (j1 == j2) << endl;

    return 0;
}



//3. Lazy Initialization with thread safe
#include <iostream>
#include <mutex>
using namespace std;

class JudgeAnalytics {

private:
    static JudgeAnalytics* judgeAnalytics;
    static mutex mtx;

    JudgeAnalytics() {
    }

public:

    static JudgeAnalytics* getInstance() {

        lock_guard<mutex> lock(mtx);

        if (judgeAnalytics == nullptr) {
            judgeAnalytics = new JudgeAnalytics();
        }

        return judgeAnalytics;
    }
};

// Define static variables
JudgeAnalytics* JudgeAnalytics::judgeAnalytics = nullptr;
mutex JudgeAnalytics::mtx;


int main() {

    JudgeAnalytics* judgeAnalytics1 =
        JudgeAnalytics::getInstance();

    JudgeAnalytics* judgeAnalytics2 =
        JudgeAnalytics::getInstance();

    cout << (judgeAnalytics1 == judgeAnalytics2) << endl;

    return 0;
}


//4. Meyers Singleton (Modern C++) 
#include <iostream>
using namespace std;v

class JudgeAnalytics {

private:

    JudgeAnalytics() {}

public:

    static JudgeAnalytics& getInstance() {

        static JudgeAnalytics instance;

        return instance;
    }
};

int main() {

    JudgeAnalytics& j1 = JudgeAnalytics::getInstance();
    JudgeAnalytics& j2 = JudgeAnalytics::getInstance();

    cout << (&j1 == &j2) << endl;
}

