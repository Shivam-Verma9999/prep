package Builder;

import Entity.AIPlayer;
import Entity.HumanPlayer;
import Entity.Player;
import Enums.PlayerTypeEnums;

public class PlayerBuilder {
    public static Player getPlayer(PlayerTypeEnums playerType, String symbol){
        switch (playerType) {
            case PlayerTypeEnums.HUMANPLAYER:
                    return new HumanPlayer(symbol,1);
            case PlayerTypeEnums.AIPLAYER:
                return new AIPlayer(symbol, 1);
            default:
                System.out.println("Invalid player type");
                return null;
        }

    }
}
