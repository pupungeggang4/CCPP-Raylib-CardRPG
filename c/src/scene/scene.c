#include "scene.h"

void (*sceneReadys[])(GameVar*) = {sceneTitleReady, sceneFileReady, sceneFieldReady, sceneBattleReady};
void (*sceneUpdates[])(GameVar*) = {sceneTitleUpdate, sceneFileUpdate, sceneFieldUpdate, sceneBattleUpdate};
void (*sceneRenders[])(GameVar*) = {sceneTitleRender, sceneFileRender, sceneFieldRender, sceneBattleRender};
void (*sceneMouseUps[])(GameVar*, Vector2, int) = {sceneTitleMouseUp, sceneFileMouseUp, sceneFieldMouseUp, sceneBattleMouseUp};
void (*sceneKeyDowns[])(GameVar*) = {sceneTitleKeyDown, sceneFileKeyDown, sceneFieldKeyDown, sceneBattleKeyDown};
