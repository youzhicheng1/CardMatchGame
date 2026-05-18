#ifndef __UNDO_MANAGER_H__
#define __UNDO_MANAGER_H__

#include "cocos2d.h"
#include <deque>


class UndoManager :public cocos2d::Ref
{
public:
	static UndoManager* create();

	enum UndoActionType {
		UNDO_MATCH,//ƥ���������
		UNDO_STACK_DRAW//���Ʋ�������
	};

	struct UndoRecord {
		UndoActionType type;
		int primaryCardId;//���ƶ�����ID
		int secondaryCardId;//�ɵ���ID
		cocos2d::Vec2 originalPos;//ԭʼλ��
	};

	void recordMatch(int movedCardId, int oldTrayCardId, const cocos2d::Vec2& originalPos);
	void recordDrawFromStack(int oldTrayCardId);

	bool hasUndoRecord() const;
	UndoRecord popUndo();

private:
	std::deque<UndoRecord> _undoStack;
};



#endif