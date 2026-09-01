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

public class Main {

    public static void main(String[] args) {

        JudgeAnalytics judgeAnalytics1 = JudgeAnalytics.getInstance();
        JudgeAnalytics judgeAnalytics2 = JudgeAnalytics.getInstance();

        System.out.println(judgeAnalytics1 == judgeAnalytics2);
    }
}
