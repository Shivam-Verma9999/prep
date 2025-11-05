package designpatterns.behavioral.State;

public class PlayingState extends PlayerState {

    public PlayingState(Player player) {
        super(player);

    }

    @Override
    public void clickPlay() {
        player.stopPlayback();
        player.changeState(new PausedState(player));
    }

    @Override
    public void clickNext() {
        player.fastForward(5);
    }

    @Override
    public void clickPrevious() {
        player.rewind(5);
    }

}
