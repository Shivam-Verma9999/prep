package Strategy;

import Entity.Board;
import Entity.Player;

public class DefaultWinStrategy implements WinStrategy {

    @Override
    public boolean checkWin(Player player, Board board) {
        return player.getPosition() == 100;
    }

}
