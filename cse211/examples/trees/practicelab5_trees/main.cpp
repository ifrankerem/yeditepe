// Playground: try your functions here and see the trees. make run
#include "Tree.h"
#include <iostream>

int main() {
    int keys[] = { 50, 30, 70, 20, 40, 60, 80, 35, 45, 65 };
    TreeNode *s = buildBST(keys, 10);

    cout << "S (turn your head to the left):\n";
    printTree(s);
    cout << "level order: " << levelString(s) << "\n";
    cout << "inorder:     " << inorderString(s) << "\n\n";

    cout << "countAtLevel(S, 3) = " << countAtLevel(s, 3) << "   (expected 4)\n";
    cout << "maxWidth(S)        = " << maxWidth(s) << "   (expected 4)\n";
    cout << "kthSmallest(S, 3)  = " << kthSmallest(s, 3) << "  (expected 35)\n";
    cout << "isAVL(S)           = " << (isAVL(s) ? "true" : "false") << " (expected true)\n\n";

    s = deleteNode(s, 30);
    cout << "after deleteNode(S, 30):\n";
    printTree(s);

    TreeNode *t = NULL;
    for (int i = 1; i <= 7; i++) t = avlInsert(t, i);
    cout << "\navlInsert 1..7:\n";
    printTree(t);

    destroyTree(s);
    destroyTree(t);
    return 0;
}
