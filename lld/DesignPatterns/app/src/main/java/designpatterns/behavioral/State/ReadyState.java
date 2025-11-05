package designpatterns.behavioral.State;

public class ReadyState extends PlayerState {

    public ReadyState(Player player) {
        super(player);
    }

    @Override
    public void clickPlay() {
        player.startPlayback();
        player.changeState(new PlayingState(player));
    }

    @Override
    public void clickNext() {
        player.nextSong();
    }

    @Override
    public void clickPrevious() {
        player.previousSong();
    }



}
