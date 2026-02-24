#include <iostream>
#include <string>
#include<random>
#include <cstring>

/// Операторы для класов 
/// 
/// C++ позволяет перегружать операторы для пользовательских типов.
/// В перечень допустимого для такой перегрузки входят структуры и классы
/// Ограничение на перегрузку:
/// Жесткие:
///		- нельзя создавать новые операторы
///		- нельзя перегружать особые операторы:
///			- ;
///			- .
///			- &(yн)
///			- new(кроме placement версии)
///			- ?: (тернарный оператор)
///			- delete
///			- {}
///			- ::
/// 
///		- нельзя перегружать поведение операторов для стандартных типов данных
/// Мягкие:
///		-  нельзя изменять поведение оператора
///		- не стоит подменять поведение одного оператора другим
///	Способф перегрузки
///		- метод класса
///		- дружественная функция
///		- внешняя функция
/// 
/// 
/// 

class MyString {
public:
	MyString():MyString(16){}
	MyString(int size) :size_(size), data_(new char[size_+1]) {}


	MyString(const char* str)
	{
		size_ = ::strlen(str);
		data_ = new char[size_ + 1] {};
		::memcpy(data_, str, size_);
	}


	~MyString() {
		if (data_){
			delete[]data_;
		}
	}

	MyString(const MyString& other) {

		size_ = other.size_;
		data_ = new char[size_ + 1] {};
		::memcpy(data_, other.data_, size_);

	}
	
	MyString& operator=(const MyString& other);
	// правило трех - если требуется деструктор,
	// конструктор копирования или оператор присваивания
	//копированием для управление ресурсами то нужно реализовать все три
	//


	//правило пяти - если в программе требуется перенос данных 
	// через конструктор переноса либо присваивание переносом то нужно 
	// реализовать все пять блоков
	// (3 из правила трех + конструктор переноса + присваивания переносом)
	//

	MyString(MyString&& other) {
		size_ = 0;
		data_ = nullptr;
		std::swap(size_, other.size_);
		std::swap(data_, other.data_);
	}

	MyString& operator=(MyString&& other) 
	{
		std::swap(size_, other.size_);
		std::swap(data_, other.data_);
	}



	//перегрузка методом класса не подходит 
	// для обоюдного использования оператора нужна дружественная функция

	friend MyString operator+(const MyString& rso,
		const MyString& lso)
	{	
		MyString result(rso.size_ + lso.size_);

		int i = 0;
		for (; i < rso.size_; i++)
		{
			result.data_[i] = rso.data_[i];

		}
		int j = 0;
		for (; j < lso.size_; j++)
		{
			result.data_[i + j] = lso.data_[j];
		}
		return result;
	}

	// для оператора[] выгодно иметь реализацию как метода
	char& operator[](int i) {
		return data_[i];
	}

	char& operator[](int i)const {
		return data_[i];
	}

	// присваивающие операторы тоже не делают как дружественные функции
	MyString& operator+=(const MyString& lso) {

		auto tmp = new char[size_ + lso.size_];
		::memcpy(tmp, data_, size_);
		::memcpy(tmp + size_, lso.data_, lso.size_);
		std::swap(tmp, data_);
		delete tmp;
		return *this;
	}

private:
	char* data_;
	int size_;
};

int main()
{
	MyString first ("Vombat");
	MyString second ("Pawuk");
	MyString res = first + second;

	MyString res2 = first + "Spyder";
	MyString res3 = "Pez" + second;
	// std::cout << res;




	return 0;
}