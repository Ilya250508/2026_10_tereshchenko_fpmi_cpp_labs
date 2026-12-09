#include "vector_impl.h"
#include <stdexcept>
#include <utility>

Vector::Vector() : data_(nullptr), size_(0), capacity_(0) {}
Vector::Vector(size_t size)
	: data_(size > 0 ? new int[size]() : nullptr), 
	
	size_(size),
	capacity_(size) {
}
Vector::Vector(std::initializer_list<int> list)
	: data_(list.size() > 0 ? new int[list.size()] : nullptr),
	size_(list.size()),
	capacity_(list.size()) {
	size_t i = 0;
	for (int value : list) {
		data_[i] = value;
		++i;
	}
}
Vector::Vector(const Vector& other)
	: data_(other.size_ > 0 ? new int[other.size_] : nullptr),
	size_(other.size_),
	capacity_(other.size_) {
	for (size_t i = 0; i < size_; ++i) {
		data_[i] = other.data_[i];
	}
}

Vector& Vector::operator=(const Vector& other) {
	Vector copy(other); 
	Swap(copy); 
	return *this;
}
Vector::~Vector() {
	delete[] data_;
}

void Vector::Swap(Vector& other) {
	std::swap(data_, other.data_);
	std::swap(size_, other.size_);
	std::swap(capacity_, other.capacity_);
}

int& Vector::operator[](size_t index) {
	return data_[index];
}
const int& Vector::operator[](size_t index) const {
	return data_[index];
}
int& Vector::At(size_t index) {
	if (index >= size_) {
		throw std::out_of_range("Vector::At: index out of range");
	}
	return data_[index];
}
const int& Vector::At(size_t index) const {
	if (index >= size_) {
		throw std::out_of_range("Vector::At: index out of range");
	}
	return data_[index];
}

size_t Vector::Size() const {
	return size_;
}
size_t Vector::Capacity() const {
	return capacity_;
}

void Vector::PushBack(int value) {
	if (size_ == capacity_) {
		Reserve(capacity_ == 0 ? 1 : capacity_ * 2);
	}
	data_[size_] = value;
	++size_;
}
void Vector::PopBack() {
	if (size_ > 0) {
		--size_;
	}
}
void Vector::Clear() {
	size_ = 0;
}
void Vector::Reserve(size_t new_capacity) {
	if (capacity_ >= new_capacity) {
		return;
	}
	int* new_data = new int[new_capacity];
	for (size_t i = 0; i < size_; ++i) {
		new_data[i] = data_[i];
	}
	delete[] data_;
	data_ = new_data;
	capacity_ = new_capacity;
}

std::ostream& operator<<(std::ostream& out, const Vector& v) {
	out << "[";
	for (size_t i = 0; i < v.Size(); ++i) {
		if (i > 0) {
			out << ", ";
		}
		out << v[i];
	}
	out << "]";
	return out;
}