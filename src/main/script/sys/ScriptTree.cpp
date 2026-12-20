#pragma ipa file
// Their vtables (weak, dead-stripped with ScriptTree_weakVtables) and the unreferenced arrays below only shape
// the ROM order of the vtables (dss::Tree before ScriptTree).
struct ScriptTreeWeakVtable3 {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
};

struct ScriptTreeWeakVtable2 {
    virtual void f0() {}
    virtual void f1() {}
};

#include "main/script/sys/ScriptTree.hpp"

char unusedScriptTree0[4];
char unusedScriptTree1[4];

bool (*ScriptTree::displayFunction_)(int);
int (*ScriptTree::getScriptCommandTypeFunction_)(int);
bool (*ScriptTree::checkStatusFunction_)();
bool (*ScriptTree::getScriptCommandClearFlag_)(int);
bool (*ScriptTree::executeFunction_)(int);
void (*ScriptTree::clearStatusFunction_)(int);

THUMB ScriptTree::ScriptTree()
{
}

THUMB ScriptTree::~ScriptTree()
{
}

THUMB void ScriptTree::setExecuteFunction(bool (*fc)(int))
{
    executeFunction_ = fc;
}

THUMB void ScriptTree::setCheckStatusFunction(bool (*fc)())
{
    checkStatusFunction_ = fc;
}

THUMB void ScriptTree::setClearStatusFunction(void (*fc)(int))
{
    clearStatusFunction_ = fc;
}

THUMB void ScriptTree::setGetScriptCommandTypeFunction(int (*fc)(int))
{
    getScriptCommandTypeFunction_ = fc;
}

THUMB void ScriptTree::setGetScriptCommandClearFlag(bool (*fc)(int))
{
    getScriptCommandClearFlag_ = fc;
}

// dead-stripped in the DS game (iOS setDisplayFunction)
THUMB void ScriptTree::setDisplayFunction(bool (*fc)(int))
{
    displayFunction_ = fc;
}

THUMB void ScriptTree::recursiveTree()
{
    while (true) {
        int cmdIndex = getCurrentNode()->getValue();
        if ((unsigned char)cmdIndex == 0xff) {
            if (isCurrentChild()) {
                moveCurrentChild();
                recursiveTree();
                moveCurrentParent(1);
            }
            return;
        }
        bool execFlag = executeFunction_(cmdIndex);
        bool endFlag = checkStatusFunction_();
        if (execFlag && isCurrentChild()) {
            moveCurrentChild();
            recursiveTree();
            moveCurrentParent(1);
        }
        if (!endFlag) {
            return;
        }
        if (isCurrentNext()) {
            moveCurrentNext();
            continue;
        }
        if (!getScriptCommandClearFlag_(getCurrentNode()->getValue())) {
            return;
        }
        while (isCurrentPrev()) {
            moveCurrentPrev();
        }
        while (isCurrentNext()) {
            clearStatusFunction_(getCurrentNode()->getValue());
            moveCurrentNext();
        }
        clearStatusFunction_(getCurrentNode()->getValue());
        return;
    }
}

THUMB void ScriptTree::display()
{
    moveCurrentRoot();
    recursiveDisplay();
}

THUMB void ScriptTree::recursiveDisplay()
{
    while (true) {
        executeFunction_(getCurrentNode()->getValue());
        if (isCurrentChild()) {
            moveCurrentChild();
            recursiveDisplay();
            moveCurrentParent(1);
        }
        if (!isCurrentNext()) {
            return;
        }
        moveCurrentNext();
    }
}

template dss::Tree<unsigned char, 160>::Tree();
template void dss::Tree<unsigned char, 160>::moveCurrentPrev();
template bool dss::Tree<unsigned char, 160>::isCurrentChild();
template bool dss::Tree<unsigned char, 160>::isCurrentNext();
template bool dss::Tree<unsigned char, 160>::isCurrentPrev();
template dss::Node<unsigned char>* dss::Tree<unsigned char, 160>::getCurrentNode();
template dss::NodeArray<unsigned char, 160>::NodeArray();
template dss::Node<unsigned char>::Node();
template unsigned char dss::Node<unsigned char>::getValue();
template void dss::Tree<unsigned char, 160>::display();
template void dss::Tree<unsigned char, 160>::recursiveTree();

void ScriptTree_weakVtables()
{
    ScriptTreeWeakVtable3 a;
    ScriptTreeWeakVtable2 b;
}
