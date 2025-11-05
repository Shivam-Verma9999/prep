package Entity;

public abstract class Player {
    private String symbol;
    private int position;

    Player(String symbol, int position){
        this.symbol = symbol;
        this.position = position;
    }

    public String getSymbol(){
        return symbol;
    };
    public int getPosition() {
        return position;
    }

    public void setPosition(int newPosition){
        position = newPosition;
    }

} 
