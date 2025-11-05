package Strategy;

import Entity.Board;
import Entity.Player;

public interface WinStrategy {
    public boolean checkWin(Player player, Board board);
}
