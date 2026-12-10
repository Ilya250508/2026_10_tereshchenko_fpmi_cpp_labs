#include "forward_list_impl.h"
#include <utility>

ForwardList::Node* ForwardList::AddAfter(Node* prev, int32_t value) {
	Node* node = new Node(value);
	node->next_ = prev->next_;
	prev->next_ = node;
	++size_;
	return node;
}
void ForwardList::Swap(ForwardList& other) {
	std::swap(before_head_, other.before_head_);
	std::swap(size_, other.size_);
}

ForwardList::Iterator ForwardList::begin() {
	return Iterator(before_head_->next_);
}
ForwardList::Iterator ForwardList::end() {
	return Iterator(nullptr);
}
ForwardList::ConstIterator ForwardList::begin() const {
	return ConstIterator(before_head_->next_);
}
ForwardList::ConstIterator ForwardList::end() const {
	return ConstIterator(nullptr);
}
ForwardList::ConstIterator ForwardList::cbegin() const {
	return ConstIterator(before_head_->next_);
}
ForwardList::ConstIterator ForwardList::cend() const {
	return ConstIterator(nullptr);
}
ForwardList::Iterator ForwardList::before_begin() {
	return Iterator(before_head_);
}
ForwardList::ConstIterator ForwardList::before_begin() const {
	return ConstIterator(before_head_);
}
ForwardList::ConstIterator ForwardList::cbefore_begin() const {
	return ConstIterator(before_head_);
}

ForwardList::ForwardList() : before_head_(new Node(0)), size_(0) {
}
ForwardList::ForwardList(const ForwardList& other) : before_head_(new Node(0)),
size_(0) {
	Node* last = before_head_;
	for (Node* current = other.before_head_->next_; current != nullptr; current =
		current->next_) {
		last = AddAfter(last, current->value_);
	}
}
ForwardList::ForwardList(size_t count, int32_t value) : before_head_(new
	Node(0)), size_(0) {
	Node* last = before_head_;
	for (size_t i = 0; i < count; ++i) {
		last = AddAfter(last, value);
	}
}
ForwardList::ForwardList(std::initializer_list<int32_t> list)
	: before_head_(new Node(0)), size_(0) {
	Node* last = before_head_;
	for (int32_t value : list) {
		last = AddAfter(last, value);
	}
}
ForwardList& ForwardList::operator=(const ForwardList& other) {
	ForwardList copy(other);
	Swap(copy);
	return *this;
}
ForwardList::~ForwardList() {
	Clear();
	delete before_head_;
}

void ForwardList::PushFront(int32_t value) {
	AddAfter(before_head_, value);
}
void ForwardList::PopFront() {
	if (before_head_->next_ == nullptr) {
		return;
	}
	Node* first = before_head_->next_;
	before_head_->next_ = first->next_;
	delete first;
	--size_;
}
void ForwardList::Remove(int32_t value) {
	Node* prev = before_head_;
	while (prev->next_ != nullptr) {
		if (prev->next_->value_ == value) {
			Node* to_delete = prev->next_;
			prev->next_ = to_delete->next_;
			delete to_delete;
			--size_;
		}
		else {
			prev = prev->next_;
		}
	}
}
void ForwardList::Clear() {
	while (before_head_->next_ != nullptr) {
		PopFront();
	}
}

bool ForwardList::FindByValue(int32_t value) {
	for (Node* current = before_head_->next_; current != nullptr; current =
		current->next_) {
		if (current->value_ == value) {
			return true;
		}
	}
	return false;
}
void ForwardList::Print(std::ostream& out) {
	bool is_first = true;
	for (Node* current = before_head_->next_; current != nullptr; current =
		current->next_) {
		if (!is_first) {
			out << ' ';
		}
		out << current->value_;
		is_first = false;
	}
}
int32_t ForwardList::Front() const {
	return before_head_->next_->value_;
}
size_t ForwardList::Size() const {
	return size_;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
	if (this == &other || other.before_head_->next_ == nullptr) {
		return;
	}
	
	Node* other_last = other.before_head_;
	while (other_last->next_ != nullptr) {
		other_last = other_last->next_;
	}
	other_last->next_ = pos.position_->next_;
	pos.position_->next_ = other.before_head_->next_;
	other.before_head_->next_ = nullptr;
	size_ += other.size_;
	other.size_ = 0;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other,
	ConstIterator it) {
	Node* before_moved = it.position_;
	Node* moved = before_moved->next_;
	if (moved == nullptr) {
		return; 
	}
	if (pos.position_ == before_moved || pos.position_ == moved) {
		return; 
	}
	before_moved->next_ = moved->next_; 
	moved->next_ = pos.position_->next_; 
	pos.position_->next_ = moved;
	--other.size_;
	++size_;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other,
	ConstIterator first,
	ConstIterator last) {
	Node* before_range = first.position_;
	Node* stop = last.position_;
	Node* range_begin = before_range->next_;
	if (range_begin == stop) {
		return; 
	}

	Node* range_end = range_begin;
	size_t count = 1;
	while (range_end->next_ != stop) {
		range_end = range_end->next_;
		++count;
	}
	before_range->next_ = stop; 
	range_end->next_ = pos.position_->next_; 
	pos.position_->next_ = range_begin;
	other.size_ -= count;
	size_ += count;
}