#pragma once

//helper metafunctions//
template <typename T>
struct is_pointer {
	static constexpr bool value = false;
};
template <typename T>
struct is_pointer<T*> {
	static constexpr bool value = true;
};
template<typename T>
const bool is_pointer_v = is_pointer<T>::value;

template<typename T>
struct remove_reference {
	using type = T;
};
template<typename T>
struct remove_reference<T&> {
	using type = T;
};
template<typename T>
struct remove_reference<T&&> {
	using type = T;
};
template<typename T>
using remove_reference_t = typename remove_reference<T>::type;

//remove_pointers//
template <typename T>
struct remove_pointers { using type = T; };
template <typename T>
struct remove_pointers<T*> {
	using type = remove_pointers<T>::type;
};
template <typename T>
using remove_pointers_t = typename remove_pointers<T>::type;

//dereference//
template <typename T>
remove_pointers_t<T>& dereference(T p)
{
	if constexpr (is_pointer_v<remove_reference_t<decltype(*p)>>)
		return dereference(*p);
	else
		return *p;
}

template<class T>
class ls_set
{
private:
	std::vector<T> data;
public:
	ls_set() : data(std::vector<T>()) {}
	void insert(T val)
	{
		//check if val is already in data
		for (auto it = data.begin(); it != data.end(); it++)
		{
			if (*it == val)
				return;
		}
		//add new data
		data.push_back(val);
	}
	void erase(T val)
	{
		auto it = data.begin();
		while (it != data.end())
		{
			if (*it == val)
				it = data.erase(it);
			else
				it++;
		}
	}
	bool find(T val)
	{
		for (auto it = data.begin(); it != data.end(); it++)
		{
			if (*it == val)
				return true;
		}
		return false;
	}
	size_t size()
	{
		return data.size();
	}
};

template<class T>
class ls_set<T*>
{
private:
	std::vector<T*> data;
public:
	ls_set() : data(std::vector<T*>()) {}
	void insert(T* p)
	{
		//check if dereferenced p is already in data
		for (auto it = data.begin(); it != data.end(); it++)
		{
			if (dereference(*it) == dereference(p))
				return;
		}
		//add new data
		data.push_back(p);
	}
	void erase(remove_pointers_t<T*> val)
	{
		auto it = data.begin();
		while (it != data.end())
		{
			if (dereference(*it) == val)
				it = data.erase(it);
			else
				it++;
		}
	}
	bool find(remove_pointers_t<T*> val)
	{
		for (auto it = data.begin(); it != data.end(); it++)
		{
			if (dereference(*it) == val)
				return true;
		}
		return false;
	}
	size_t size()
	{
		return data.size();
	}
};