package designpatterns.behavioral.State;

public class StateDemo {

    public static void main(String[] args){
        Player player = new Player();
        player.clickNext();
        player.clickNext();
        player.clickPlay();
        player.clickPlay();
        player.clickPrevious();
        player.clickPrevious();
        player.clickPlay();
    }

}
