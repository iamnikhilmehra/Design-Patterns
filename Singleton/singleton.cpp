//1. Eager Initialization (Thread-safe)
// Caveat: if another global object's constructor calls getInstance() from a different .cpp file,
// `instance` may not be constructed yet (static initialization order fiasco). Meyers (#4) avoids this.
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
using namespace std;

class JudgeAnalytics {

private:

    JudgeAnalytics() {}

public:
    // without these, `JudgeAnalytics copy = JudgeAnalytics::getInstance();` creates a second object
    JudgeAnalytics(const JudgeAnalytics&) = delete;
    JudgeAnalytics& operator=(const JudgeAnalytics&) = delete;

    static JudgeAnalytics& getInstance() {

        // thread-safe since C++11: a function-local static is initialized exactly once
        static JudgeAnalytics instance;

        return instance;
    }
};

int main() {

    JudgeAnalytics& j1 = JudgeAnalytics::getInstance();
    JudgeAnalytics& j2 = JudgeAnalytics::getInstance();

    cout << (&j1 == &j2) << endl;
}

