#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include "cocos2d.h"
#include "utils/GameConstants.h"
#include "views/CardView.h"
#include "models/CardModel.h"

class GameView : public cocos2d::Layer {
public:
    virtual bool init();
    CREATE_FUNC(GameView);

    void addCardToPlayField(CardView* cardView);
    void setTrayCardView(CardView* cardView);
    void addCardToStack(CardView* cardView);

    cocos2d::Node* getPlayFieldNode() const { return _playFieldNode; }
    cocos2d::Node* getTrayNode() const { return _trayNode; }
    cocos2d::Vec2 getTrayPosition() const { return cocos2d::Vec2(540, 290); }

    void setupStackTouch(std::function<void()> onTap);
    void setupTrayTouch(std::function<void()> onTap);

    void playMatchAnimation(int cardId, std::function<void()> callback);
    void playUndoAnimation(int cardId, const cocos2d::Vec2& to, std::function<void()> callback);

    CardView* getCardViewById(int cardId);

private:
    cocos2d::Node* _playFieldNode;
    cocos2d::Node* _trayNode;
    cocos2d::Node* _stackNode;

    cocos2d::LayerColor* _playFieldBg;
    cocos2d::LayerColor* _bottomBg;

    std::map<int, CardView*> _cardViewMap;
};

#endif
