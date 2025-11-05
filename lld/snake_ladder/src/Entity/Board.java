package Entity;

import java.util.HashMap;
import java.util.Map;

public class Board {
    private int size;

    private Map<Integer, Integer> snakes;
    private Map<Integer, Integer> ladders;

    public Board(int size) {
        this.size = size;
        snakes = new HashMap<>();
        ladders = new HashMap<>();
    }

    public int getSize(){
        return size;
    };

    public void addSnake(Snake snake){
        snakes.put(snake.getHeadPosition(), snake.getTailPosition());
    }
    public void addLadder(Ladder ladder){
        ladders.put(ladder.getStartingPosition(), ladder.getEndingPosition());
    }

    private int getFinalPosition(int currentPosition, int roll){
        int newPosition = currentPosition + roll;
        // check roll 100 roll
        if(newPosition > getSize() ){
            System.out.println("skipping roll as new pos above 100");
            return currentPosition;
        }

        // check snakes 
        if(snakes.containsKey(newPosition)){
            System.out.println(">snake at " + newPosition);
            newPosition = snakes.get(newPosition);
        }
        // check ladders
        if(ladders.containsKey(newPosition)){
            System.out.println(">ladder at " +  newPosition);
            newPosition = ladders.get(newPosition);
        }
        return newPosition;
    }

    public void makeMove(Player player, int roll){
        int currentPlayerPosition = player.getPosition();
        int newPosition = getFinalPosition(currentPlayerPosition, roll);


        if(currentPlayerPosition == newPosition)
            return;
        
        System.out.println(" moved to " + newPosition);
        player.setPosition(newPosition);
    }

    public void printBoard(){
        System.out.println("print board");
        boolean ltr = true;
        StringBuilder printer = new StringBuilder();
        
        for(int i=getSize(); i >0; i--){
            StringBuilder level = new StringBuilder();
            int j = i-10;
            for(;i != j ;i--){
                String itoS = String.valueOf(i);
                String spaces = "";
                
                for(int s =0; s < 4-itoS.length(); s++)spaces+= " ";
                StringBuilder sl = new StringBuilder( itoS.toString() +spaces);
                level.append( !ltr ? sl.reverse().toString() : sl);
                
            }
            i++;
            if(!ltr) printer.append(level.reverse().append("\n") );
            else printer.append(level.append("\n"));
            ltr = !ltr;
        
        }

        System.out.println(printer);


    }
}
