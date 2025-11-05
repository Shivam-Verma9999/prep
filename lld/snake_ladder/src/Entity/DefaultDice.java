package Entity;

public class DefaultDice extends Dice {

    public DefaultDice(int faces) {
        super(faces);
    }

    @Override
    public int roll() {
        return (int)(1 + Math.random()*faces);
    }
    
}
