#pragma once

#include <iostream>

class List
{
private:
	using T = int;
public:
	List() = default;
	List(const List& other);
	List& operator=(const List& other);
	~List();

	bool empty() const;
	std::size_t size() const;
	std::size_t capacity() const;

	void insert(std::size_t index, const T& value);
	void push_back(const T& value);
	void erase(std::size_t index);
	void pop_back();

	T& operator[](std::size_t index);
	const T& operator[](std::size_t index) const;

private:
	T* m_Arr{ nullptr };
	std::size_t m_Size{ 0 };
	std::size_t m_Capacity{ 0 };
};

std::ostream& operator<<(std::ostream& os, const List& list);