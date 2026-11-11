#include "picture.hpp"
#include <iostream>
#include <utility>

Picture::Picture() 
    : head(nullptr), tail(nullptr)
{
}

Picture::Picture(const Picture& other)
    : head(nullptr), tail(nullptr)
{
    for (ListNode* current = other.head;current != nullptr; current = current->next) {
        add(*(current->shape));

    }
}

Picture::Picture(Picture&& other)
    : head(other.head), tail(other.tail)
{
    other.head = nullptr;
    other.tail = nullptr;
}
void Picture::swap(Picture& other){
    ListNode* temp_head = other.head;
    ListNode* temp_tail = other.tail;

    other.head = head;
    other.tail = tail;

    head = temp_head;
    tail = temp_tail;
}

Picture& Picture::operator=(const Picture& other) {
    Picture temp = other;
    swap(temp);
    return *this;
}

Picture& Picture::operator=(Picture&& other) {
    swap(other);
    return *this;
}

void Picture::add(const Shape& shape) {
    ListNode* p = new ListNode{shape.clone(), nullptr};

    if (head == nullptr){
        head = p;
    }
    else{
        tail->next = p;
    }

    tail = p;
}

void Picture::print_all(std::ostream& out) const {
    for (ListNode* current = head; current != nullptr; current = current->next){
        current->shape->print(out);
        current->shape->draw(out);
    }

}

void Picture::draw_all(std::ostream& out) const {
    for (ListNode* current = head; current != nullptr; current = current->next){
        current->shape->draw(out);
    }
}

double Picture::total_area() const {
    double total = 0.0;
    for (ListNode* current = head; current != nullptr; current = current->next){
        total += current->shape->area();
    }
    return total;
}

Picture::~Picture() {
    ListNode* current = head;

    while (current != nullptr) {
        ListNode* next = current->next;
        delete current->shape;
        delete current;
        current = next;
    }
}
