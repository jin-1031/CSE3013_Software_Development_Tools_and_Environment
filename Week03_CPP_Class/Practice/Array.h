#ifndef ARRAY_H
#define ARRAY_H
#include <vector>

class Array{
	protected:
		std::vector<int> data;
		int len;
	public:
			Array(int size);
			virtual ~Array() = default;

			int length() const;

			int& operator[](int i);
			int operator[](int i)const;

			void print();
};
#endif
