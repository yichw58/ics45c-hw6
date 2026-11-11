#include "picture.hpp"
#include <iostream>
#include <utility>

Picture::Picture() 
    : head(nullptr), tail(nullptr)
{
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
}

