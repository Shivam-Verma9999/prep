package Entity;

public abstract class Ladder {
    private int startingPosition;
    private int endingPosition;

    public Ladder(int startingPosition, int endingPosition){
        this.startingPosition = startingPosition;
        this.endingPosition = endingPosition;
    }

    public int getStartingPosition(){
        return startingPosition;
    }

    public int getEndingPosition(){
        return endingPosition;
    }

}
