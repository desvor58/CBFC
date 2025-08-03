#pragma once

#include <iostream>
#include <delib/delib.hpp>
#include <map>
#include "args.hpp"

enum class TokenType
{
	TYPE,
	IDENT,
	OP_EQ,
	OP_PLUS,
	OP_MINUS,
	OP_STAR,
	OP_SLASH,
	NUM,
	SEMICOLON,
	LPARENT,
	RPARENT,
	LBRACKET,
	RBRACKET,
	KW_IF,
	SPEC,
};

struct Token
{
	TokenType type;
	std::string val;

	Token(TokenType t, std::string v="")
	{
		type = t;
		val = v;
	}
};

#define caseT(T) case TokenType::T: type = #T; break
std::ostream &operator<<(std::ostream &stream, Token t)
{
	std::string type = "";
	switch (t.type) {
		caseT(TYPE);
		caseT(IDENT);
		caseT(OP_EQ);
		caseT(OP_PLUS);
		caseT(OP_MINUS);
		caseT(OP_STAR);
		caseT(OP_SLASH);
		caseT(NUM);
		caseT(SEMICOLON);
		caseT(LPARENT);
		caseT(RPARENT);
		caseT(LBRACKET);
		caseT(RBRACKET);
		caseT(KW_IF);
		caseT(SPEC);
	}
	stream << "type: " << type << ", " << "val: " << t.val;
	return stream;
}

class Tokenizer
{
	Args args;
	std::string text;
	u64 pos;

	std::vector<Token> toks;
	std::string buf;

public:
	Tokenizer(Args _args, std::string _src_text)
	{
		args = _args;
		text = _src_text;
		pos = 0;
		toks = {};
		buf = "";
	}

	std::vector<Token> tokenization()
	{
		for (; pos < text.size(); pos++) {
			if (text[pos] == '/' && text[pos + 1] == '/') {
				while (text[++pos] != '\n') {}
			} else
			if (text[pos] == '/' && text[pos + 1] == '*') {
				pos++;
				while (++pos < text.size()) {
					if (text[pos] == '*' && text[pos + 1] == '/') break;
				}
			} else
			if (text[pos] == '(') {
				toks.push_back(Token(TokenType::LPARENT, "("));
			} else
			if (text[pos] == ')') {
				toks.push_back(Token(TokenType::RPARENT, ")"));
			} else
			if (text[pos] == '{') {
				toks.push_back(Token(TokenType::LBRACKET, "{"));
			} else
			if (text[pos] == '}') {
				toks.push_back(Token(TokenType::RBRACKET, "}"));
			} else
			if (text[pos] == '=') {
				toks.push_back(Token(TokenType::OP_EQ, "="));
			} else
			if (text[pos] == '+') {
				toks.push_back(Token(TokenType::OP_PLUS, "+"));
			} else
			if (text[pos] == '-') {
				toks.push_back(Token(TokenType::OP_MINUS, "-"));
			} else
			if (text[pos] == '*') {
				toks.push_back(Token(TokenType::OP_STAR, "*"));
			} else
			if (text[pos] == '/') {
				toks.push_back(Token(TokenType::OP_SLASH, "/"));
			} else
			if (text[pos] == ';') {
				toks.push_back(Token(TokenType::SEMICOLON, ";"));
			} else
			if (isalpha(text[pos]) || text[pos] == '_') {
				do {
					buf += text[pos++];
				} while (isalpha(text[pos]) || isdigit(text[pos]) || text[pos] == '_');

				buf_analis();
				buf = "";
				pos--;
			} else
			if (isdigit(text[pos]) || (text[pos] == '-' && isdigit(text[pos + 1]))) {
				do {
					buf += text[pos++];
				} while (isdigit(text[pos]));

				toks.push_back(Token(TokenType::NUM, buf));
				buf = "";
				pos--;
			}
		}

		return toks;
	}

private:

	void buf_analis()
	{
		if (buf == "trap") {
			toks.push_back(Token(TokenType::SPEC, buf));
		} else
		if (buf == "if") {
			toks.push_back(Token(TokenType::KW_IF, buf));
		} else
		if (buf == "int"
		 || buf == "short"
		 || buf == "char") {
		 	toks.push_back(Token(TokenType::TYPE, buf));
		} else {
			toks.push_back(Token(TokenType::IDENT, buf));
		}
	}
};