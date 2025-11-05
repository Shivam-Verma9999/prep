import java.io.InputStream;
import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;

import Builder.PlayerBuilder;
import Entity.Board;
import Entity.DefaultDice;
import Entity.Dice;
import Entity.Player;
import Enums.GameState;
import Enums.PlayerTypeEnums;
import Strategy.DefaultRollingStrategy;
import Strategy.DefaultWinStrategy;
import Strategy.RollingStrategy;
import Strategy.WinStrategy;

public class Game {
    
    private Board board;
    private Dice dice;
    private List<Player> players;
    private int currentPlayerInd; 
    private GameState gameState;
    private WinStrategy winStrategy;
    private RollingStrategy rollingStrategy;


    public Game(int size){
        board = new Board(100);
        gameState = GameState.NOT_STARTED;
        winStrategy = new DefaultWinStrategy();
        rollingStrategy = new DefaultRollingStrategy();
        dice = new DefaultDice(6);
        players = new ArrayList<Player>();
        players.add(PlayerBuilder.getPlayer(PlayerTypeEnums.HUMANPLAYER,"1"));
        players.add(PlayerBuilder.getPlayer(PlayerTypeEnums.HUMANPLAYER,"2"));
        currentPlayerInd = 0;

    }

    public void start(){
        gameState = GameState.RUNNING;
        while(gameState == GameState.RUNNING){
            // board.printBoard();

            players.forEach(_player -> {
                System.out.println("player " + _player.getSymbol() + " at " + _player.getPosition());
            });
            System.out.println("\n\n");

            Player currentPlayer = getCurrentPlayer();
            takeTurn(currentPlayer);

            if(winStrategy.checkWin(currentPlayer, board)){
                System.out.println("player " + currentPlayer.getSymbol() + " won!!!");
                gameState = GameState.OVER;
                return;
            }

            switchPlayer();

        }

    }

    private void takeTurn(Player currentPlayer){
        // Scanner scanner = new Scanner(System.in);
        System.out.println("==current player " + currentPlayer.getSymbol() + " at " + currentPlayer.getPosition());
        System.out.println("press enter key to roll");
    
        // scanner.nextLine();/
        int roll = rollingStrategy.roll(dice);
        board.makeMove(currentPlayer, roll);

    }

    public Player getCurrentPlayer(){
        
        return players.get((currentPlayerInd  > players.size()-1 ? 0 : currentPlayerInd));
    }

    private void switchPlayer(){
        currentPlayerInd = (currentPlayerInd+1)%players.size();
    }

    public Board getBoard(){
        return board;
    }

}
