#include "List.h"

#include <stdexcept>

List::List(const List& other)
	: m_Arr{ new T[other.capacity()] }
	, m_Size{ other.size() }
	, m_Capacity{ other.capacity() }
{
	for (size_t i{}; i < other.size(); ++i)
		m_Arr[i] = other[i];
}

List& List::operator=(const List& other)
{
	//this->~List();
	std::destroy_at(this);
	//new (this) List(other);
	std::construct_at(this, other);
	return *this;
}

List::~List()
{
	delete[] m_Arr;
}

bool List::empty() const {
	return size() == 0;
}
std::size_t List::size() const {
	return m_Size;
}
std::size_t List::capacity() const {
	return m_Capacity;
}

void List::insert(std::size_t index, const T& value)
{
	if (index > size())
		throw std::out_of_range("Index was out of range");

	if (size() != capacity()) {
		for (std::size_t i{ size() }; i > index; --i)
			m_Arr[i] = m_Arr[i - 1];
		m_Arr[index] = value;
		++m_Size;
	}
	else {
		auto new_capacity{ capacity() > 0 ? capacity() * 2 : 1 };
		auto new_arr{ new T[new_capacity] };

		for (std::size_t i{}; i < index; ++i)
			new_arr[i] = m_Arr[i];
		for (std::size_t i{ m_Size }; i > index; --i)
			new_arr[i] = m_Arr[i - 1];

		new_arr[index] = value;

		++m_Size;
		m_Capacity = new_capacity;

		delete[] m_Arr;
		m_Arr = new_arr;

	}
}

void List::push_back(const T& value)
{
	insert(size(), value);
}

void List::erase(std::size_t index)
{
	if (index >= size())
		throw std::out_of_range("Index was out of range");

	for (std::size_t i{ index }; i < size() - 1; ++i)
		m_Arr[i] = m_Arr[i + 1];
	--m_Size;
}

void List::pop_back()
{
	erase(size() - 1);
}

List::T& List::operator[](std::size_t index)
{
	return m_Arr[index];
}
const List::T& List::operator[](std::size_t index) const
{
	return m_Arr[index];
}

std::ostream& operator<<(std::ostream& os, const List& list)
{
	for (std::size_t i{}; i < list.size(); ++i)
		os << list[i] << ' ';
	os << std::endl;

	return os;
}