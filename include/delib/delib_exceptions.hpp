#pragma once

#include <iostream>
#include <exception>

std::string __delib_exception_class_name_to_msg(std::string name)
{
	std::string res = "";
	for (char c : name)
	{
		if (isupper(c)) res += " ";
		res += tolower(c);
	}
	return res;
}

#define delib_exception_class_gen(name)							\
	class name : std::exception 								\
	{															\
		std::string msg;										\
	public:														\
		name(std::string supinfo = "")							\
		{														\
			msg += __delib_exception_class_name_to_msg(#name);  \
			if (!supinfo.empty()) msg += " (" + supinfo + ")";	\
		}														\
		const char *what() const noexcept override				\
		{														\
			return msg.c_str();									\
		}														\
	}

namespace de::exception
{
	delib_exception_class_gen(FileNotBeOpened);
}