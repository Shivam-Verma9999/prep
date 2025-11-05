package Entity;

public class DefaultLadder extends Ladder {

    public DefaultLadder(int startingPosition, int endingPosition) {
        super(startingPosition, endingPosition);
        assert startingPosition < endingPosition;
    }
    
}
