#include <iostream>
#include "TAVLTree.h"

using namespace std;

int main()
{
    test();
    AVLTree<int> avl;
    avl.Insert(10);
    avl.Insert(20);
    avl.Insert(30);
    avl.Insert(40);
    avl.Insert(50);
    avl.Insert(25);

    avl.Print((PATHS)2);

    avl.Remove(30);

    cout << endl;
    avl.Print((PATHS)2);
}