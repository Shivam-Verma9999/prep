package Strategy;

import Entity.Dice;

public class DefaultRollingStrategy implements RollingStrategy {

    @Override
    public int roll(Dice dice) {
        int finalRoll = 0;
        int rolled = dice.roll();
        System.out.println("rolled " + rolled);
        while(rolled == 6){
            System.out.println("==rolling again");
            finalRoll += rolled;
            rolled = dice.roll();
            System.out.println("rolled " + rolled);
        }
        finalRoll +=  rolled;

        return finalRoll;
    }
    
}
