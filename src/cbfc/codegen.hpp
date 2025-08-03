#pragma once

#include <iostream>
#include <delib/delib.hpp>
#include <string>
#include <format>
#include <stack>

#include "tokenizer.hpp"
#include "../bfasm/bfasm.hpp"

class CodeGenerator
{
	Args args;
	std::vector<Token> toks;
	u64 pos;
	u16 stkaddr;

	std::string asm_text;

	struct var_info
	{
		std::string name;
		std::string type;
		u16 addr;
	};
	struct namespece_info
	{
		std::map<std::string, var_info> vars;
		u16								last_stkaddr;
	};
	std::stack<namespece_info> namespace_stack = {};

public:
	CodeGenerator(Args _args, std::vector<Token> _toks)
	{
		args = _args;
		toks = _toks;
		asm_text = "";
		stkaddr = 0;
		pos = 0;
	}

	std::string generate()
	{
		asm_text += "@reg ahr\n"
					"@reg alr\n"
					"@reg bhr\n"
					"@reg blr\n\n";
		
		for (int i = 0; i < 5; i++) {
			asm_text += "rgt 1\n"
						"wrt 128\n";
		}

		namespace_parse(0, toks.size());

		return asm_text;
	}

private:
	inline void _stk_push(std::string &trgt, std::string num)
	{
		trgt += "wrt " + num + "\n";
		trgt += "rgt 1\n";
		stkaddr++;
	}

	void stk_push(std::string &trgt, std::string num, std::string type)
	{
		int inum = std::stoi(num);
		if (type == "char") {
			_stk_push(trgt, std::to_string(inum | 0x80));
		} else
		if (type == "short" || type == "int") {
		}
	}

	struct expr_ret
	{
		std::string code;
		std::string type;
	};
	expr_ret expr_parse(std::vector<Token> expr, bool toreal = false)
	{
		std::string code = "";
		std::string type = "";

		if (expr.size() == 1) {
			if (expr[0].type == TokenType::NUM) {
				int num = std::stoi(expr[0].val);
				if ((num >= -64 && num <= 63)) {
					type = "char";
					code += std::format("wwa alr {} 128\n", std::to_string((u8)num | 0x80));
				} else {
					type = "short";
					code += std::format("wwa ahr {} 128\n", std::to_string((u8)(num>>8) | 0x80));
					code += std::format("wwa alr {} 128\n", std::to_string((u8)num | 0x80));
				}
			} else
			if (expr[0].type == TokenType::IDENT) {
				if (namespace_stack.top().vars[expr[0].val].type == "char") {
					type = "char";
					code += std::format("cpy {} alr 128\n", namespace_stack.top().vars[expr[0].val].addr);
				} else
				if (namespace_stack.top().vars[expr[0].val].type == "short") {
					type = "short";
					code += std::format("cpy {} ahr 128\n", namespace_stack.top().vars[expr[0].val].addr);
					code += std::format("cpy {} alr 128\n", namespace_stack.top().vars[expr[0].val].addr + 1);
				}
			}
		} else {
			for (int i = 0; i < expr.size(); i++) {
				if (expr[i].type == TokenType::OP_PLUS) {
					expr_ret ex1 = expr_parse(de::slise(expr, 0, i));
					expr_ret ex2 = expr_parse(de::slise(expr, i + 1, -1));

					code += ex2.code;
					code += "cpy ahr bhr 128\n"
							"cpy alr blr 128\n";
					code += ex1.code;
					code += "toa ahr\n"
							"mns 128\n" // clear ahr
							"rgt 1\n"
							"mns 128\n" // clear alr
							"rgt 1\n"
							"mns 128\n" // clear bhr
							"rgt 1\n"
							"mns 128\n" // clear blr
							"itr [-<<+>>]\n"
							"plsrpt 128\n"
							"lft 1\n"
							"itr [-<<+>>]\n"
							"plsrpt 128\n";
					code += "lft 1\n"
							"plsrpt 128\n"
							"lft 1\n"
							"plsrpt 128\n";
				} else
				if (expr[i].type == TokenType::OP_MINUS) {
					expr_ret ex1 = expr_parse(de::slise(expr, 0, i));
					expr_ret ex2 = expr_parse(de::slise(expr, i + 1, -1));

					code += ex2.code;
					code += "cpy ahr bhr 128\n"
							"cpy alr blr 128\n"
							"cpy asr bsr 128\n";
					code += ex1.code;
					code += "sub bhr ahr 128\n"
							"sub blr alr 128\n"
							"sub bsr asr 128\n";
				}
			}
		}
		code += "toa ahr\n";
		if (toreal) {
			code += "mns 128\n"
					"rgt 1\n"
					"mns 128\n"
					"lft 1\n";
		}
		return {code, type};
	}

	void decl()
	{
		std::string name = toks[pos + 1].val;

		if (toks[pos + 2].type == TokenType::OP_EQ) {
			namespace_stack.top().vars[name] = (var_info){name, toks[pos].val, stkaddr};

			int offset = 3;
			while (toks[pos + offset].type != TokenType::SEMICOLON) offset++;
			expr_ret expr = expr_parse(de::slise(toks, pos + 3, pos + offset));

			asm_text += expr.code;
			if (toks[pos].val == "char") {
				asm_text += std::format("cpy alr {} 128\nrgt 1\n", stkaddr++);
			} else
			if (toks[pos].val == "short" || toks[pos].val == "int") {
				asm_text += std::format("cpy ahr {} 128\nrgt 1\n", stkaddr++);
				asm_text += std::format("cpy alr {} 128\nrgt 1\n", stkaddr++);
			}
		}

		pos += 4;
	}
	
	void namespace_parse(u64 start, u64 end)
	{
		u64 old_pos = pos;
		pos = start;

		namespace_stack.push({});
		namespace_stack.top().vars = {};
		namespace_stack.top().last_stkaddr = stkaddr;

		while (pos < end) {
			if (toks[pos].type == TokenType::TYPE) {
				decl();
			} else
			if (toks[pos].type == TokenType::KW_IF) {
				if_state();
			} else
			if (toks[pos].type == TokenType::SPEC) {
				if (toks[pos].val == "_cbfc_trap") {
					asm_text += "trap\n";
				}
				pos++;
			}
			asm_text += "\n";
			pos++;
		}

		asm_text += "toa " + std::to_string(stkaddr) + "\n";
		for (int i = 0; i < stkaddr - namespace_stack.top().last_stkaddr; i++) {
			asm_text += "itr <[-]\n";
		}
		stkaddr = namespace_stack.top().last_stkaddr;
		if (stkaddr != namespace_stack.top().last_stkaddr) {
			std::cout << "Error: 1 " << stkaddr << "  " << namespace_stack.top().last_stkaddr << std::endl;
		}
		namespace_stack.pop();

		pos = old_pos;
	}

	void if_state()
	{
		if (toks[pos + 1].type == TokenType::LPARENT) {
			std::vector<Token> cond = {};
			pos++;
			while (toks[++pos].type != TokenType::RPARENT) {
				cond.push_back(toks[pos]);
			}
			expr_ret ex = expr_parse(cond, true);
			asm_text += ex.code;
			asm_text += "inz alr\n";
			if (toks[pos + 1].type == TokenType::LBRACKET) {
				u64 start = pos + 2;
				pos++;
				while (toks[++pos].type != TokenType::RBRACKET) {}
				u64 end = pos;
				namespace_parse(start, end);
				asm_text += "iez alr\nend\n";
			} else {
				exit(1);
			}
		}
	}
};