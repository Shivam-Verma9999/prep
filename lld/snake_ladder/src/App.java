import Entity.DefaultLadder;
import Entity.Snake;

public class App {
    public static void main(String[] args) throws Exception {
        System.out.println("Hello,1 World!");
        Game game = new Game(100);
        game.getBoard().addLadder(new DefaultLadder(10, 20));
        game.getBoard().addLadder(new DefaultLadder(15, 30));
        game.getBoard().addLadder(new DefaultLadder(50, 70));
        game.getBoard().addLadder(new DefaultLadder(45, 60));

        game.getBoard().addSnake(new Snake(46, 30));
        game.getBoard().addSnake(new Snake(26, 15));
        game.getBoard().addSnake(new Snake(36, 27));
        game.getBoard().addSnake(new Snake(56, 47));

        game.start();


    }
}
