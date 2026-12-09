#pragma once
#include <initializer_list>
#include <iostream>
#include <stdexcept>
class Vector {
public:
	
	Vector(); 
	explicit Vector(size_t size); 
	Vector(std::initializer_list<int> list); 
	Vector(const Vector& other); 
	
	Vector& operator=(const Vector& other);
	~Vector();
	
	void Swap(Vector& other);
	
	int& operator[](size_t index);
	const int& operator[](size_t index) const;
	int& At(size_t index);
	const int& At(size_t index) const;
	
	size_t Size() const;
	size_t Capacity() const;
	
	void PushBack(int value);
	void PopBack();
	void Clear();
	void Reserve(size_t new_capacity);
private:
	int* data_; 
	size_t size_; 
	size_t capacity_; 
};

std::ostream& operator<<(std::ostream& out, const Vector& v); 
