#pragma once
#include "TAVLTreeNode.h"
#include "../InterfIter/AbstrIter.h"

template <typename T>
class AVLTree
{
private:
	AVLNode<T>* root;
	size_t size;

public:

	AVLTree()
	{
		root = nullptr;
		size = 0;
	}

	AVLTree(T data)
	{
		root = new AVLNode<T>(data);
		size = 1;
	}

	AVLTree(const AVLTree<T>& other)
	{
		root = copyNodes(other.root);
	}

	AVLTree(AVLTree<T>&& other) noexcept : root(other.root), size(other.size)
	{
		other.root = nullptr;
		other.size = 0;
	}

	AVLTree<T>& operator =(const AVLTree<T>& other)
	{
		return AVLTree<T>(other);
	}

	AVLTree<T>& operator =(AVLTree<T>&& other)
	{
		if (this != &other)
		{
			return AVLTree<T>(other);
		}
		return *this;
	}

	/// <summary>
	/// Вывод прохода дерева
	/// Сложность O(n)
	/// </summary>
	/// <param name="choice">Выбор прохода</param>
	void Print(PATHS choice)
	{
		path<T>(root, choice);
	}


	/// <summary>
	/// Вывод прохода дерева в вектор
	/// Сложность O(n)
	/// </summary>
	/// <param name="choice">Выбор прохода</param>
	/// <param name="vec">Вектор для записи результата прохода</param>
	void Print(PATHS choice, vector<T>& vec)
	{
		path<T>(root, choice, vec);
	}

	void Insert(T data)
	{
		root = insert(root, data);
		size += 1;
	}

	void Remove(T data)
	{
		try
		{
			Find(data);
			remove<T>(root, data);
			size -= 1;
			if (size == 0)
			{
				root = nullptr;
			}
		}
		catch (out_of_range)
		{
			return;
		}
	}

	T Find(T data)
	{
		return find<T>(data, root);
	}

	int Count()
	{
		return count(root);
	}

	int Depth()
	{
		return depth(root);
	}

	/// <summary>
	/// Очистка дерева
	/// </summary>
	void clear()
	{
		deletetree(root);
		root = nullptr;
		size = 0;
	}

	/// <summary>
	/// Проверка на пустое дерево
	/// Сложность O(1)
	/// </summary>
	/// <returns>1-пустое, 0-непустое</returns>
	bool empty()
	{
		if (!root)
		{
			return 1;
		}
		return 0;
	}

	~AVLTree()
	{
		deletetree(root);
	}

};

void test();