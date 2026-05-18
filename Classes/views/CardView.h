#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"
#include "models/CardModel.h"
class CardView : public cocos2d::Node
{
public:
    static CardView* create(const CardModel* model);
    static void applyFaceUpDisplay(cocos2d::Node* card, const CardModel* model);
    bool initWithModel(const CardModel* model);
    int getCardId() const { return _cardId; }

    void setOnClickCallback(std::function<void(int)> callback) { _onClickCallback = callback; }
    void setupTouchListener();  // public: call after reparent to restore listener

private:
    int _cardId;
    std::function<void(int)> _onClickCallback;
};

#endif