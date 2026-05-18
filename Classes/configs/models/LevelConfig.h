#ifndef __LEVEL_CONFIG_H__
#define __LEVEL_CONFIG_H__

#include "cocos2d.h"
#include <vector>
#include <string>

// ========== 枚举定义 ==========

// 花色：梅花、方块、红桃、黑桃
enum CardSuitType {
    CST_NONE = -1,
    CST_CLUBS,          // 梅花 ♣ = 0
    CST_DIAMONDS,       // 方块 ♦ = 1
    CST_HEARTS,         // 红桃 ♥ = 2
    CST_SPADES,         // 黑桃 ♠ = 3
    CST_NUM_CARD_SUIT_TYPES
};

// 牌面点数：A, 2, 3, ..., K
enum CardFaceType {
    CFT_NONE = -1,
    CFT_ACE,            // A = 0
    CFT_TWO,            // 2 = 1
    CFT_THREE,          // 3 = 2
    CFT_FOUR,           // 4 = 3
    CFT_FIVE,           // 5 = 4
    CFT_SIX,            // 6 = 5
    CFT_SEVEN,          // 7 = 6
    CFT_EIGHT,          // 8 = 7
    CFT_NINE,           // 9 = 8
    CFT_TEN,            // 10 = 9
    CFT_JACK,           // J = 10
    CFT_QUEEN,          // Q = 11
    CFT_KING,           // K = 12
    CFT_NUM_CARD_FACE_TYPES
};

//单张卡牌的关卡配置
struct CardConfigItem {
    int cardFace;
    int cardSuit;
    float posX;
    float posY;
};

//整个关卡的配置
struct LevelConfig {
    int levelId;
    std::vector<CardConfigItem> playfield;
    std::vector<CardConfigItem> stack;
};


#endif