package designpatterns.behavioral.State;

public abstract class PlayerState implements State {
    protected Player player;

    public PlayerState(Player player){
        this.player = player;
    }
}
