/*
| Type                                     | Object Created                | Thread-safe | Memory Efficient                           |
| ---------------------------------------- | ----------------------------- | ----------- | ------------------------------------------ |
| **Early Initialization (Eager Loading)** | During class loading          | ✅ Yes       | ❌ No                                       |
| **Lazy Initialization**                  | On first `getInstance()` call | ❌ No        | ✅ Yes                                      |
| **Lazy + `synchronized`**                | On first `getInstance()` call | ✅ Yes       | ✅ Yes (with some synchronization overhead) |
*/


//This is called Early Initialization (or Eager Loading). so it is thread safe
class JudgeAnalytics{
    private static final JudgeAnalytics judgeAnalytics = new JudgeAnalytics();
    
    private JudgeAnalytics(){
    }
    
    public static JudgeAnalytics getInstance(){
        return judgeAnalytics;
    }
}

public class Main{
    public static void main(String[] args){
        JudgeAnalytics judgeAnalytics = JudgeAnalytics.getInstance();
        JudgeAnalytics judgeAnalytics2 = JudgeAnalytics.getInstance();
        
        System.out.println(judgeAnalytics2 == judgeAnalytics);
    }
}


//Lazy Loading, not thread safe
class JudgeAnalytics {
    private static JudgeAnalytics judgeAnalytics;

    private JudgeAnalytics() {
    }
    public static JudgeAnalytics getInstance() {

        if (judgeAnalytics == null) {
            judgeAnalytics = new JudgeAnalytics();
        }

        return judgeAnalytics;
    }
}

public class Main {
    public static void main(String[] args) {
        JudgeAnalytics judgeAnalytics1 = JudgeAnalytics.getInstance();
        JudgeAnalytics judgeAnalytics2 = JudgeAnalytics.getInstance();

        System.out.println(judgeAnalytics1 == judgeAnalytics2);
    }
}

//Lazy loading (thread safe using synchronized)
class JudgeAnalytics {

    private static JudgeAnalytics judgeAnalytics;

    private JudgeAnalytics() {
    }

    public static synchronized JudgeAnalytics getInstance() {

        if (judgeAnalytics == null) {
            judgeAnalytics = new JudgeAnalytics();
        }

        return judgeAnalytics;
    }
}

/*
2. Double-checked locking
class JudgeAnalytics {
    //volatile ensures that when one thread creates/publishes the Singleton, other threads see the correctly initialized object 
    //rather than a stale/inappropriately reordered view.
    private static volatile JudgeAnalytics instance;

    private JudgeAnalytics() {
    }

    public static JudgeAnalytics getInstance() {

        if (instance == null) {

            synchronized (JudgeAnalytics.class) {

                if (instance == null) {
                    instance = new JudgeAnalytics();
                }
            }
        }

        return instance;
    }
}


3. Bill Pugh Singleton (sometimes called the Bill Pugh Singleton pattern).

It is a Java-specific way of implementing a lazy, thread-safe Singleton without using synchronized on getInstance().
class JudgeAnalytics {

    private JudgeAnalytics() {
    }

    private static class SingletonHelper {
        private static final JudgeAnalytics INSTANCE = new JudgeAnalytics();
    }

    public static JudgeAnalytics getInstance() {
        return SingletonHelper.INSTANCE;
    }
}

*/

public class Main {

    public static void main(String[] args) {

        JudgeAnalytics judgeAnalytics1 = JudgeAnalytics.getInstance();
        JudgeAnalytics judgeAnalytics2 = JudgeAnalytics.getInstance();

        System.out.println(judgeAnalytics1 == judgeAnalytics2);
    }
}
