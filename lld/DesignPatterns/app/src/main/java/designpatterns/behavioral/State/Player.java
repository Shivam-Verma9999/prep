package designpatterns.behavioral.State;

public class Player {

    private State state;
    private Boolean playing =false;

    public Player(){
        state = new ReadyState(this);
    }

    public void setPlaying(Boolean playing){
        this.playing = playing;
    }

    public Boolean getPlaying(){return playing;}

    public void changeState(State state){
        System.out.println("== state changed from " + this.state.getClass().getSimpleName() + " to " + state.getClass().getSimpleName());
        this.state = state;
    }

    public void clickPlay(){
        state.clickPlay();
    }
    public void clickNext(){
        state.clickNext();
    };
    public void clickPrevious(){
        state.clickPrevious();
    };


    public void startPlayback(){
        System.out.println("started playback");
    }

    public void stopPlayback(){
        System.out.println("stopped playback");
    }

    public void nextSong(){
        System.out.println(" next song");
    }

    public void previousSong(){
        System.out.println("previous song");
    }

    public void fastForward(int i) {
        System.out.println("fast forwarding by " + i);
    }

    public void rewind(int i) {
        System.out.println("rewind by " + i);
    }


}
