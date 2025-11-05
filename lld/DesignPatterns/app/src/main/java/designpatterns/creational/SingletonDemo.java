package designpatterns.creational;


public class SingletonDemo {
    public static void main(String[] args){
        Singleton singleton = Singleton.getInstance();
        singleton = Singleton.getInstance();
        singleton.showMessage();
    }    
}
