#pragma once
#include "LinkedList.h"

template <typename T>
class Stack : public LinkedList<T>{
	public:
		virtual bool Delete (T &element){

			if(this->first == nullptr) {
				return false;
			}

            element = this->first->data;

			Node<T> *tmp = this->first;
			this->first = this->first->link;
			this->current_size--;
			delete tmp;
			return true;

		}
};
