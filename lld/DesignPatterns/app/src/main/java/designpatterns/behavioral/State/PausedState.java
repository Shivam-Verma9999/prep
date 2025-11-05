package designpatterns.behavioral.State;

public class PausedState extends PlayerState {

    public PausedState(Player player) {
        super(player);
    }

    @Override
    public void clickPlay() {
        player.startPlayback();
        player.changeState(new PlayingState(player));
    }

    @Override
    public void clickNext() {
        System.out.println(" nothing do to for click next in paused state");
    }

    @Override
    public void clickPrevious() {
        System.out.println(" nothing do to for click previosu in paused state");
    }

}
