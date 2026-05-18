#ifndef __PLAY_FIELD_CONTROLLER_H__
#define __PLAY_FIELD_CONTROLLER_H__

#include "cocos2d.h"
#include "models/GameModel.h"
#include "views/GameView.h"
#include "managers/UndoManager.h"

class PlayFieldController :public cocos2d::Ref
{
public:
	static PlayFieldController* create(GameModel* model, GameView* view, UndoManager* undoMgr);
	void handleCardClick(int cardId);

private:
	bool isMatchable(CardModel* a, CardModel* b);
	void replaceTrayWithPlayfieldCard(int cardId);
	void checkGameOver();

	GameModel* _gameModel;
	GameView* _gameView;
	UndoManager* _undoManager;
};


#endif