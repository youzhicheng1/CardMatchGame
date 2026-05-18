#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "cocos2d.h"
#include "models/GameModel.h"
#include "views/GameView.h"
#include "views/CardView.h"
#include "configs/models/LevelConfig.h"
#include "configs/loaders/LevelConfigLoader.h"
#include "services/GameModelFromLevelGenerator.h"
#include "managers/UndoManager.h"
#include "controllers/PlayFieldController.h"
#include "controllers/StackController.h"

class GameController : public cocos2d::Ref {
public:
    static GameController* create();
    void startGame(int levelId, cocos2d::Scene* scene);
    void handleUndoClick();
    void onStackClick();

private:
    void initPlayField();
    void initTray();
    void initStack();

    GameModel* _gameModel;
    GameView* _gameView;
    UndoManager* _undoManager;
    PlayFieldController* _playFieldController;
    StackController* _stackController;
};

#endif
