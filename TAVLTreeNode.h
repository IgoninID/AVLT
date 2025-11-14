#pragma once
#include <iostream>
#include <vector>
#include <stack>

/// <summary>
/// Перечисление для различных способов обхода бинарного дерева
/// </summary>
enum class PATHS { nlr, nrl, lnr, rnl, lrn, rln, iter };

using enum PATHS; // Использование перечисления PATHS для упрощения доступа к его значениям

using namespace std; // Использование стандартного пространства имен для упрощения кода

template <typename T>
class AVLNode
{
public:
	T data;
	unsigned char height;
	AVLNode* left;
	AVLNode* right;

	AVLNode()
	{
		this->data = NULL;
		left = nullptr;
		right = nullptr;
	}

	AVLNode(T data)
	{
		this->data = data;
		left = nullptr;
		right = nullptr;
	}
};

template <typename T>
void fixHeight(AVLNode<T>* node)
{
	unsigned char l = height(node->left);
	unsigned char r = height(node->right);
	node->height = (l > r ? l : r) + 1;
}

template <typename T>
AVLNode<T>* rotateRight(AVLNode<T>* node)
{
	AVLNode<T>* q = node->left;
	node->left = q->right;
	q->right = node;
	fixHeight(node);
	fixHeight(q);
	return q;
}

template <typename T>
AVLNode<T>* rotateLeft(AVLNode<T>* node)
{
	AVLNode<T>* q = node->right;
	node->right = q->left;
	q->left = node;
	fixHeight(node);
	fixHeight(q);
	return q;
}

template <typename T>
AVLNode<T>* balance(AVLNode<T>* node)
{
	fixHeight(node);
	if (bFactor(node) == 2)
	{
		if (bFactor(node->right) < 0)
			node->right = rotateRight(node->right);
		return rotateLeft(node);
	}
	if (bFactor(node) == -2)
	{
		if (bFactor(node->left) > 0)
			node->left = rotateLeft(node->left);
		return rotateRight(node);
	}
	return node;
}

template <typename T>
unsigned char height(AVLNode<T>* node)
{
	return node ? node->height : 0;
}

template <typename T>
int bFactor(AVLNode<T>* node)
{
	return height(node->right) - height(node->left);
}

template <typename T>
AVLNode<T>* insert(AVLNode<T>* node, T data)
{
	if (!node)
	{
		return new AVLNode<T>(data);
	}

	if (data < node->data)
	{
		node->left = insert<T>(node->left, data);
	}
	else
	{
		node->right = insert<T>(node->right, data);
	}
	return balance(node);
}

template <typename T>
AVLNode<T>* findMin(AVLNode<T>* node)
{
	return node->left ? findMin(node->left) : node;
}

template <typename T>
AVLNode<T>* removeMin(AVLNode<T>* node)
{
	if (node->left == nullptr)
	{
		return node->right;
	}
	node->left = removeMin(node->left);
	return balance(node);
}

template <typename T>
AVLNode<T>* remove(AVLNode<T>* node, T data)
{
	if (!node)
	{
		return nullptr;
	}
	if (data < node->data)
	{
		node->left = remove(node->left, data);
	}
	else if (data > node->data)
	{
		node->right = remove(node->right, data);
	}
	else
	{
		AVLNode<T>* q = node->left;
		AVLNode<T>* r = node->right;
		delete node;
		if (!r) return q;
		AVLNode<T>* min = findMin(r);
		min->right = removeMin(r);
		min->left = q;
		return balance(min);
	}
	return balance(node);
}

/// <summary>
/// Обход дерева в прямом порядке (NLR: узел, левое поддерево, правое поддерево)
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
template <typename T>
void NLR(const AVLNode<T>* curr)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		cout << curr->data << " "; // Вывод данных текущего узла
		NLR(curr->left); // Рекурсивный вызов для левого поддерева
		NLR(curr->right); // Рекурсивный вызов для правого поддерева
	}
}

/// <summary>
/// Обход дерева в прямом порядке с сохранением данных в вектор
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <param name="vec">Вектор для хранения данных</param>
template <typename T>
void NLR(const AVLNode<T>* curr, vector<T>& vec)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		vec.push_back(curr->data); // Добавление данных текущего узла в вектор
		NLR(curr->left, vec); // Рекурсивный вызов для левого поддерева
		NLR(curr->right, vec); // Рекурсивный вызов для правого поддерева
	}
}

/// <summary>
/// Обход дерева в обратном прямом порядке (NRL: узел, правое поддерево, левое поддерево)
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
template <typename T>
void NRL(const AVLNode<T>* curr)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		cout << curr->data << " "; // Вывод данных текущего узла
		NRL(curr->right); // Рекурсивный вызов для правого поддерева
		NRL(curr->left); // Рекурсивный вызов для левого поддерева
	}
}

/// <summary>
/// Обход дерева в обратном прямом порядке с сохранением данных в вектор
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <param name="vec">Вектор для хранения данных</param>
template <typename T>
void NRL(const AVLNode<T>* curr, vector<T>& vec)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		vec.push_back(curr->data); // Добавление данных текущего узла в вектор
		NRL(curr->right, vec); // Рекурсивный вызов для правого поддерева
		NRL(curr->left, vec); // Рекурсивный вызов для левого поддерева
	}
}

/// <summary>
/// Обход дерева в симметричном порядке (LNR: левое поддерево, узел, правое поддерево)
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
template <typename T>
void LNR(const AVLNode<T>* curr)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		LNR(curr->left); // Рекурсивный вызов для левого поддерева
		cout << curr->data << " "; // Вывод данных текущего узла
		LNR(curr->right); // Рекурсивный вызов для правого поддерева
	}
}

/// <summary>
/// Обход дерева в симметричном порядке с сохранением данных в вектор
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <param name="vec">Вектор для хранения данных</param>
template <typename T>
void LNR(const AVLNode<T>* curr, vector<T>& vec)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		LNR(curr->left, vec); // Рекурсивный вызов для левого поддерева
		vec.push_back(curr->data); // Добавление данных текущего узла в вектор
		LNR(curr->right, vec); // Рекурсивный вызов для правого поддерева
	}
}

/// <summary>
/// Обход дерева в обратном симметричном порядке (RNL: правое поддерево, узел, левое поддерево)
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
template <typename T>
void RNL(const AVLNode<T>* curr)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		RNL(curr->right); // Рекурсивный вызов для правого поддерева
		cout << curr->data << " "; // Вывод данных текущего узла
		RNL(curr->left); // Рекурсивный вызов для левого поддерева
	}
}

/// <summary>
/// Обход дерева в обратном симметричном порядке с сохранением данных в вектор
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <param name="vec">Вектор для хранения данных</param>
template <typename T>
void RNL(const AVLNode<T>* curr, vector<T>& vec)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		RNL(curr->right, vec); // Рекурсивный вызов для правого поддерева
		vec.push_back(curr->data); // Добавление данных текущего узла в вектор
		RNL(curr->left, vec); // Рекурсивный вызов для левого поддерева
	}
}

/// <summary>
/// Обход дерева в обратном порядке (LRN: левое поддерево, правое поддерево, узел)
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
template <typename T>
void LRN(const AVLNode<T>* curr)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		LRN(curr->left); // Рекурсивный вызов для левого поддерева
		LRN(curr->right); // Рекурсивный вызов для правого поддерева
		cout << curr->data << " "; // Вывод данных текущего узла
	}
}

/// <summary>
/// Обход дерева в обратном порядке с сохранением данных в вектор
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <param name="vec">Вектор для хранения данных</param>
template <typename T>
void LRN(const AVLNode<T>* curr, vector<T>& vec)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		LRN(curr->left, vec); // Рекурсивный вызов для левого поддерева
		LRN(curr->right, vec); // Рекурсивный вызов для правого поддерева
		vec.push_back(curr->data); // Добавление данных текущего узла в вектор
	}
}

/// <summary>
/// Обход дерева в обратном порядке (RLN: правое поддерево, левое поддерево, узел)
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
template <typename T>
void RLN(const AVLNode<T>* curr)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		RLN(curr->right); // Рекурсивный вызов для правого поддерева
		RLN(curr->left); // Рекурсивный вызов для левого поддерева
		cout << curr->data << " "; // Вывод данных текущего узла
	}
}

/// <summary>
/// Обход дерева в обратном порядке с сохранением данных в вектор
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <param name="vec">Вектор для хранения данных</param>
template <typename T>
void RLN(const AVLNode<T>* curr, vector<T>& vec)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		RLN(curr->right, vec); // Рекурсивный вызов для правого поддерева
		RLN(curr->left, vec); // Рекурсивный вызов для левого поддерева
		vec.push_back(curr->data); // Добавление данных текущего узла в вектор
	}
}

/// <summary>
/// Итеративный обход дерева в прямом порядке с использованием стека
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
template <typename T>
void iterPath(const AVLNode<T>* curr)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		const AVLNode<T>* temp; // Временный указатель на узел
		stack<const AVLNode<T>* > s; // Стек для хранения узлов
		s.push(curr); // Добавление текущего узла в стек
		while (!s.empty()) // Пока стек не пуст
		{
			temp = s.top(); // Получение верхнего узла из стека
			s.pop(); // Удаление верхнего узла из стека
			cout << temp->data << " "; // Вывод данных текущего узла
			if (temp->right) // Если существует правое поддерево
				s.push(temp->right); // Добавление правого узла в стек
			if (temp->left) // Если существует левое поддерево
				s.push(temp->left); // Добавление левого узла в стек
		}
	}
}

/// <summary>
/// Итеративный обход дерева в прямом порядке с сохранением данных в вектор
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <param name="vec">Вектор для хранения данных</param>
template <typename T>
void iterPath(const AVLNode<T>* curr, vector<T>& vec)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		const AVLNode<T>* temp; // Временный указатель на узел
		stack<const AVLNode<T>* > s; // Стек для хранения узлов
		s.push(curr); // Добавление текущего узла в стек
		while (!s.empty()) // Пока стек не пуст
		{
			temp = s.top(); // Получение верхнего узла из стека
			s.pop(); // Удаление верхнего узла из стека
			vec.push_back(temp->data); // Добавление данных текущего узла в вектор
			if (temp->right) // Если существует правое поддерево
				s.push(temp->right); // Добавление правого узла в стек
			if (temp->left) // Если существует левое поддерево
				s.push(temp->left); // Добавление левого узла в стек
		}
	}
}

/// <summary>
/// Выбор способа обхода дерева
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <param name="choice">Тип обхода (из перечисления PATHS)</param>
template <typename T>
void path(const AVLNode<T>* curr, PATHS choice)
{
	switch (choice) // Выбор способа обхода
	{
	case (PATHS)0: // NLR
		NLR<T>(curr); // Вызов прямого обхода
		break;
	case (PATHS)1: // NRL
		NRL<T>(curr); // Вызов обратного прямого обхода
		break;
	case (PATHS)2: // LNR
		LNR<T>(curr); // Вызов симметричного обхода
		break;
	case (PATHS)3: // RNL
		RNL<T>(curr); // Вызов обратного симметричного обхода
		break;
	case (PATHS)4: // LRN
		LRN<T>(curr); // Вызов обратного обхода
		break;
	case (PATHS)5: // RLN
		RLN<T>(curr); // Вызов обратного обхода (RLN)
		break;
	case (PATHS)6: // iter
		iterPath(curr); // Вызов итеративного обхода
		break;
	}
}


/// <summary>
/// Выбор способа обхода дерева с сохранением данных в вектор
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <param name="choice">Тип обхода (из перечисления PATHS)</param>
/// <param name="vec">Вектор для хранения данных</param>
template <typename T>
void path(const AVLNode<T>* curr, PATHS choice, vector<T>& vec)
{
	switch (choice) // Выбор способа обхода
	{
	case (PATHS)0: // NLR
		NLR<T>(curr, vec); // Вызов прямого обхода с сохранением в вектор
		break;
	case (PATHS)1: // NRL
		NRL<T>(curr, vec); // Вызов обратного прямого обхода с сохранением в вектор
		break;
	case (PATHS)2: // LNR
		LNR<T>(curr, vec); // Вызов симметричного обхода с сохранением в вектор
		break;
	case (PATHS)3: // RNL
		RNL<T>(curr, vec); // Вызов обратного симметричного обхода с сохранением в вектор
		break;
	case (PATHS)4: // LRN
		LRN<T>(curr, vec); // Вызов обратного обхода с сохранением в вектор
		break;
	case (PATHS)5: // RLN
		RLN<T>(curr, vec); // Вызов обратного обхода (RLN) с сохранением в вектор
		break;
	case (PATHS)6: // iter
		iterPath(curr, vec); // Вызов итеративного обхода с сохранением в вектор
		break;
	}
}

/// <summary>
/// Подсчет количества узлов в дереве
/// Сложность O(n)
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <returns>Количество узлов</returns>
template <typename T>
size_t count(AVLNode<T>* curr)
{
	if (curr == nullptr) // Если узел пустой
	{
		return 0; // Возврат 0
	}
	return 1 + count<T>(curr->left) + count<T>(curr->right); // Подсчет узлов в текущем узле и поддеревьях
}

/// <summary>
/// Вычисление глубины дерева
/// Сложность O(n)
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <returns>Глубина дерева</returns>
template <typename T>
int depth(AVLNode<T>* curr)
{
	if (curr == nullptr) // Если узел пустой
	{
		return -1; // Возврат -1 (пустое дерево)
	}
	int left = depth<T>(curr->left); // Вычисление глубины левого поддерева
	int right = depth<T>(curr->right); // Вычисление глубины правого поддерева
	return max(left, right) + 1; // Возврат максимальной глубины + 1
}

/// <summary>
/// Поиск узла с заданными данными
/// Сложность O(logn) - сбалансированное, O(n) - несбалансрованное
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="data">Искомые данные</param>
/// <param name="curr">Указатель на текущий узел</param>
/// <returns>Данные найденного узла</returns>
template <typename T>
T find(T data, AVLNode<T>* curr)
{
	if (curr == nullptr) // Если узел пустой
	{
		throw out_of_range("Нет такого элемента"); // Выброс исключения
	}
	if (data == curr->data) // Если данные найдены
	{
		return curr->data; // Возврат данных узла
	}
	if (data < curr->data) // Если данные меньше текущего узла
	{
		return find<T>(data, curr->left); // Рекурсивный поиск в левом поддереве
	}
	if (data > curr->data) // Если данные больше текущего узла
	{
		return find<T>(data, curr->right); // Рекурсивный поиск в правом поддереве
	}
}

/// <summary>
/// Функция копирования дерева из дерева
/// Сложность O(n)
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
/// <returns>Указатель на новое дерево</returns>
template <typename T>
AVLNode<T>* copyNodes(AVLNode<T>* curr)
{
	if (curr)
	{
		AVLNode<T>* temp = new AVLNode<T>();
		temp->data = curr->data;
		temp->left = copyNodes(curr->left);
		temp->right = copyNodes(curr->right);
		return temp;
	}
	return nullptr;
}

/// <summary>
/// Удаление дерева и освобождение памяти
/// Сложность O(n)
/// </summary>
/// <typeparam name="T">Тип данных узла</typeparam>
/// <param name="curr">Указатель на текущий узел</param>
template <typename T>
void deletetree(AVLNode<T>* curr)
{
	if (curr) // Проверка, существует ли текущий узел
	{
		deletetree(curr->left); // Рекурсивное удаление левого поддерева
		deletetree(curr->right); // Рекурсивное удаление правого поддерева
		delete curr; // Освобождение памяти текущего узла
	}
}