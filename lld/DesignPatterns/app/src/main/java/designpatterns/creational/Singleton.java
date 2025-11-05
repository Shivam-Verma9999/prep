package designpatterns.creational;

public class Singleton {

    private static Singleton instance;

    private Singleton() {
        System.out.println("Singleton instance created");
    }

    public static Singleton getInstance() {
        if (instance == null) {
            instance = new Singleton();  
            System.out.println("Creating new instance of Singleton");
        } else {
            System.out.println("Reusing existing Singleton instance");
        }
        return instance;
    }

    public void showMessage() {
        System.out.println("Hello from the Singleton instance!");
    }
}
