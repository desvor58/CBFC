#pragma once

#include <delib/delib.hpp>
#include <algorithm>
#include <iostream>
#include <vector>
#include <format>
#include <cmath>
#include <map>

#include "args.hpp"

class BFASMError : std::exception
{
	std::string msg;
public:
	BFASMError(std::string info)
	{
		msg = info;
	}
	BFASMError(const char *info)
	{
		msg = std::string(info);
	}
	const char *what() const noexcept override
	{
		return msg.c_str();
	}
};

static BFASMArgs args;
static std::string res_text = "";
static std::vector<std::string> toks = {};
static int pos = 0;

static std::map<std::string, int> consts = {};
static std::map<std::string, int> regs = {};
static std::string accreg = "";

std::string rpt(char c, int num)
{
	std::string res = "";
	for (int i = 0; i < num; i++) {
		res += c;
	}
	return res;
}

std::string gen_mulver(int num, int factor)
{
	std::string res = "";
	res += ">" + rpt('+', num / factor);
	res += "[-<" + rpt('+', factor) + ">]<";
	return res;
}

std::string wrt(int num)
{
	std::vector<int> factors = {};

	for (int i = 10; i > 0; i--) {
		if (num % i == 0) {
			factors.push_back(i);
		}
	}

	std::vector<std::string> variants = {};
	variants.push_back(rpt('+', num));  // rpt version

	for (int factor : factors) {
		variants.push_back(gen_mulver(num, factor));
	}

	return de::min_size_of(variants);
}

int addr_parse(std::string str)
{
	if (regs.count(str)) {
		return regs[str];
	}
	if (consts.count(str)) {
		return consts[str];
	}

	std::vector<int> reg_addrs = {};
	for (auto r : regs) {
		reg_addrs.push_back(r.second);
	}
	return consts["stack_start"] + std::stoi(str);
}

std::string _get_arg()
{
	if (toks[pos + 1] == "__END__" || pos + 1 >= toks.size()) {
		throw BFASMError(std::string("expected argument"));
	}
	return toks[++pos];
}
#define get_arg(dst) try {dst = _get_arg();} catch (BFASMError &err) {throw err;}
#define get_arg_int(dst) std::string _##dst;  															\
						 get_arg(_##dst);     															\
						 if (!de::str::sisd(_##dst) && !consts.count(_##dst))							\
						 	 throw BFASMError(std::string("expected number")); 							\
						 if (consts.count(_##dst)) dst = consts[_##dst]; else							\
						 dst = std::stoi(_##dst);
#define get_arg_addr(dst) std::string _##dst;  															\
						  get_arg(_##dst);     															\
						  dst = addr_parse(_##dst);

std::string nul()
{
	return "[-]";
}

std::string toa(int addr)
{
	return "[<]" + rpt('>', addr);
}

std::string mov(int src, int dst)
{
	std::string res = "";

	res += toa(dst) + nul();
	if (dst > src) {
		res += rpt('<', dst - src);
		res += "[-" + rpt('>', dst - src) + "+" + rpt('<', dst - src) + "]";
	} else {
		res += rpt('>', src - dst);
		res += "[-" + rpt('<', src - dst) + "+" + rpt('>', src - dst) + "]";
	}

	return res;
}

std::string gen_mulver_wwa(int addr, int num, int factor, int fill)
{
	std::string res = "";
	res += toa(regs[accreg]) + nul();
	res += rpt('+', num / factor);
	res += "[-" + rpt('>', abs(regs[accreg] - addr)) + rpt('+', factor) + rpt('<', abs(regs[accreg] - addr)) + "]" + rpt('+', fill);
	return res;
}

std::string wwa(int addr, int num, int fill)
{
	std::vector<int> factors = {};

	for (int i = 10; i > 0; i--) {
		if (num % i == 0) {
			factors.push_back(i);
		}
	}

	std::vector<std::string> variants = {};
	variants.push_back(toa(addr) + nul() + rpt('+', num));  // rpt version

	for (int factor : factors) {
		variants.push_back(gen_mulver_wwa(addr, num, factor, fill));
	}

	return de::min_size_of(variants);
}

int math_parser_get_val(std::string tok)
{
	if (consts.count(tok)) return consts[tok];
	if (de::str::sisd(tok)) return std::stoi(tok);
	std::cout << tok << "  ватафак мазафака?" << std::endl;
	exit(1);
}
int math_parser(std::vector<std::string> expr)
{
	if (expr.size() == 1) {
		return math_parser_get_val(expr[0]);
	} else
	if (expr.size() == 3) {
		if (expr[1] == "+") {
			return math_parser_get_val(expr[0]) + math_parser_get_val(expr[2]);
		}
		if (expr[1] == "-") {
			return math_parser_get_val(expr[0]) - math_parser_get_val(expr[2]);
		}
	}
	std::cout << "error: хз там чет не так пошло крч" << std::endl;
	exit(1);
}

std::string assembling(std::string src_text, BFASMArgs _args)
{
	args = _args;

	for (std::string line : de::str::split(src_text, '\n')) {
		for (std::string tok : de::str::split(line, ' ')) {
			toks.push_back(tok);
		}
		toks.push_back("__END__");
	}

	regs["nlr"] = 0;
	regs["cpr"] = 0;
	accreg = "cpr";
	int hreg = 0;
	for (int i = 0; i < toks.size(); i++) {
		if (toks[i] == "@reg") {
			int _i = i;
			std::string name = toks[i + 1];
			regs[name] = hreg++;
			i += 1;
			while (toks[++i] != "__END__") {
				if (toks[i] == "stdval") {
					res_text +=  wrt(std::stoi(toks[i + 1])) + "\n";
				}
			}
			for (int j = _i; j < i + 1; j++) {
				toks[j] = "";
			}
		}
	}

	std::vector<int> reg_addrs = {};
	for (auto r : regs) {
		reg_addrs.push_back(r.second);
	}
	consts["stack_start"] = *std::max_element(reg_addrs.begin(), reg_addrs.end()) + 1;

	bool traps = false;

	for (int i = 0; i < toks.size(); i++) {
		if (toks[i] == "@const") {
			int _i = i;
			std::string name = toks[i + 1];
			std::vector<std::string> expr = {};
			i += 2;
			while (toks[i] != "__END__") {
				expr.push_back(toks[i++]);
			}
			consts[name] = math_parser(expr);

			for (int j = _i; j < i + 1; j++) {
				toks[j] = "";
			}
		}
	}

	int is_cond = 0;
	int cond_addr = 0;

	for (; pos < toks.size(); pos++) {
		if (toks[pos] == "/" && toks[pos + 1] == "/") {
			while (toks[++pos] == "__END__") {}
		}
		if (toks[pos].empty() || toks[pos] == "__END__") continue;
		if (toks[pos] == "itr") {
			res_text += toks[++pos];
		} else
		if (toks[pos] == "inz") {
			get_arg_addr(cond_addr);

			res_text += toa(cond_addr) + "[";
			is_cond = 1;
		} else
		if (toks[pos] == "iez" && is_cond == 1) {
			res_text += "[-]-[<]]";
			res_text += rpt('>', cond_addr);
			res_text += "+[-" + rpt('<', cond_addr) + "+";
			is_cond = 2;
		} else
		if (toks[pos] == "end" && is_cond == 2) {
			res_text += "[<]]";
			is_cond = 0;
		} else
		if (toks[pos] == "trap") {
			res_text += '!';
		} else
		if (toks[pos] == "traps") {
			traps = !traps;
		} else
		if (toks[pos] == "sub") {
			int src;
			int dst;
			int num;
			get_arg_addr(src);
			get_arg_addr(dst);
			get_arg_addr(num);

			res_text += toa(src);
			if (dst > src) {
				res_text += "[-" + rpt('>', dst - src) + "-" + rpt('<', dst - src) + "]";
			} else {
				res_text += "[-" + rpt('<', src - dst) + "-" + rpt('>', src - dst) + "]";
			}
			res_text += toa(src) + rpt('+', num);
		} else
		if (toks[pos] == "add") {
			int src;
			int dst;
			int num;
			get_arg_addr(src);
			get_arg_addr(dst);
			get_arg_addr(num);

			res_text += toa(src);
			if (dst > src) {
				res_text += "[-" + rpt('>', dst - src) + "+" + rpt('<', dst - src) + "]";
			} else {
				res_text += "[-" + rpt('<', src - dst) + "+" + rpt('>', src - dst) + "]";
			}
			res_text += toa(src) + rpt('+', num);
		} else
		if (toks[pos] == "cpy") {
			int src;
			int dst;
			int num;  // каким числом заполнить accreg
			get_arg_addr(src);
			get_arg_addr(dst);
			get_arg_int(num);

			res_text += toa(dst) + nul() + '<';
			res_text += mov(src, regs[accreg]);
			res_text += rpt('<', abs(src - regs[accreg]));
			if (dst > src) {
				res_text += "[-" + rpt('>', src - regs[accreg]) + "+" + rpt('>', dst - src) + "+" + rpt('<', abs(dst - regs[accreg])) + "]";
			} else {
				res_text += "[-" + rpt('>', dst - regs[accreg]) + "+" + rpt('>', src - dst) + "+" + rpt('<', abs(src - regs[accreg])) + "]";
			}
			res_text += rpt('+', num);
		} else
		if (toks[pos] == "wwa") {
			int addr = 0;
			int num  = 0;
			int fill = 0;
			get_arg_addr(addr);
			get_arg_int(num);
			get_arg_int(fill);
			
			res_text += wwa(addr, num, fill);
		} else
		if (toks[pos] == "wrt") {
			int num = 0;
			get_arg_int(num);

			res_text += nul();
			res_text += wrt(num);
		} else
		if (toks[pos] == "mov") {
			int src = 0;
			int dst = 0;
			get_arg_addr(src);
			get_arg_addr(dst);

			res_text += mov(src, dst);
		} else
		if (toks[pos] == "toa") {
			int addr = 0;
			get_arg_addr(addr);
			res_text += toa(addr);
		} else
		if (toks[pos] == "nul") {
			res_text += nul();
		} else
		if (toks[pos] == "pls") {
			int num = 0;
			get_arg_int(num);

			res_text += wrt(num);
		} else
		if (toks[pos] == "plsrpt") {
			int num = 0;
			get_arg_int(num);

			res_text += rpt('+', num);
		} else
		if (toks[pos] == "mns") {
			int num = 0;
			get_arg_int(num);

			res_text += rpt('-', num);
		} else
		if (toks[pos] == "rgt") {
			int num = 0;
			get_arg_int(num);

			res_text += rpt('>', num);
		} else
		if (toks[pos] == "lft") {
			int num = 0;
			get_arg_int(num);

			res_text += rpt('<', num);
		} else
		if (toks[pos] == "lps") {
			res_text += '[';
		} else
		if (toks[pos] == "lpe") {
			res_text += ']';
		} else {
			throw BFASMError(std::string(std::string("unknow command (") + toks[pos] + std::string(")")));
		}

		if (traps) res_text += "!";
		if (args.NLs) res_text += '\n';
		pos++;
	}

	return res_text;
}