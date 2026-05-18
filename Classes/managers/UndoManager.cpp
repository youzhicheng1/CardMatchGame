#include "managers/UndoManager.h"

UndoManager* UndoManager::create() {
	UndoManager* mgr = new (std::nothrow) UndoManager();
	if (mgr) mgr->autorelease();
	return mgr;
}

void UndoManager::recordMatch(int movedCardId, int oldTrayCardId, const cocos2d::Vec2& originalPos)
{
	UndoRecord record;
	record.type = UNDO_MATCH;
	record.primaryCardId = movedCardId;
	record.secondaryCardId = oldTrayCardId;
	record.originalPos = originalPos;
	_undoStack.push_back(record);
}

void UndoManager::recordDrawFromStack(int oldTrayCardId)
{
	UndoRecord record;
	record.type = UNDO_STACK_DRAW;
	record.primaryCardId = -1;
	record.secondaryCardId = oldTrayCardId;
	_undoStack.push_back(record);
}

bool UndoManager::hasUndoRecord() const
{
	return !_undoStack.empty();
}

UndoManager::UndoRecord UndoManager::popUndo()
{
	UndoRecord record = _undoStack.back();
	_undoStack.pop_back();
	return record;
}


