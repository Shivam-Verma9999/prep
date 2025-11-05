package Entity;

public abstract class Dice {
    int faces;

    Dice(int faces){
        this.faces = faces;
    };    

    public abstract int roll();

}
