#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>
#include "args.hpp"
#include <delib/delib.hpp>

#define arrT char
#define arrS 65536
#define lstack_size 1000
#define dbg_mem_print_line_size 50

static Args args;
static arrT arr[arrS] = {};
static u32  ptr = 0;
static u64 lstack[lstack_size] = {};
static u32 lstackp = 0;
static std::string prgm = "";
static u64  ci = 0;

static u64 lpc = 0;

u32 addr_parse(std::string str)
{
	u32 res = 0;

	if (str[0] == '.') {
		res = ptr + std::stoi(de::str::slise(str, 1, -1));
	} else
	if (str[0] == '@') {
		res = arrS;
	} else {
		res = std::stoi(str);
	}
	return res;
}

static std::vector<std::vector<std::string>> aw_comms = {};

bool dbg_comm_handle(std::vector<std::string> scomm)
{
	if (scomm.empty()) {
		return true;
	} else
	if (scomm[0] == "awclr") {
		aw_comms.clear();
	} else
	if (scomm[0] == "awdel") {
		if (scomm.size() < 2) return false;
		std::vector<std::string> comm = de::slise(scomm, 1, -1);

		aw_comms.erase(std::find(aw_comms.begin(), aw_comms.end(), comm));

		aw_comms.clear();
	} else
	if (scomm[0] == "ainf") {
		if (scomm.size() < 3) return false;
		std::cout << "lpc: " << lpc << std::endl;
		std::cout << "ptr: " << ptr << "  val: " << +arr[ptr] << std::endl;
		std::cout << "ci: " << ci << "  curcomm: " << prgm[ci] << std::endl;

		u32 a1 = addr_parse(scomm[1]);
		u32 a2 = addr_parse(scomm[2]);

		for (int i = a1; i < a2; i++) {
			if (i == ptr) std::cout << de::cmd::back_col(0, 120, 120);
			std::cout << +(u8)arr[i] << " ";
			if (i == ptr) std::cout << de::cmd::txt_col_reset();
			if (((i - a1) % dbg_mem_print_line_size == 0) && (i - a1 != 0)) {
				std::cout << std::endl;
			}
		}
		std::cout << std::endl;
	} else
	if (scomm[0] == "inf") {
		std::cout << "ptr: " << ptr << "  val: " << +arr[ptr] << std::endl;
		std::cout << "ci: " << ci << "  curcomm: " << prgm[ci] << std::endl;
	} else
	if (scomm[0] == "ptr") {
		std::cout << "ptr: " << ptr << "  val: " << +arr[ptr] << std::endl;
	} else
	if (scomm[0] == "mem") {
		if (scomm.size() < 3) return false;
		u32 a1 = addr_parse(scomm[1]);
		u32 a2 = addr_parse(scomm[2]);

		for (int i = a1; i < a2; i++) {
			if (i == ptr) std::cout << de::cmd::back_col(0, 120, 120);
			std::cout << +(u8)arr[i] << " ";
			if (i == ptr) std::cout << de::cmd::txt_col_reset();
			if (((i - a1) % dbg_mem_print_line_size == 0) && (i - a1 != 0)) {
				std::cout << std::endl;
			}
		}
		std::cout << std::endl;
	}

	return false;
}

bool dbg_handle()
{
	for (auto c : aw_comms) {
		dbg_comm_handle(c);
	}

	std::string comm = "";
	std::cout << ":";
	std::getline(std::cin, comm);

	std::vector<std::string> scomm = de::str::split(comm, ' ');

	if (scomm.empty()) return true;

	if (scomm[0] == "aw") {
		scomm.erase(scomm.begin());
		aw_comms.push_back(scomm);
	}

	if (dbg_comm_handle(scomm)) return true;

	return false;
}

void step_stdbf()
{
	int skip_brackets = 0;
	switch (prgm[ci]) {
		case '+':
			arr[ptr]++;
			break;
		case '-':
			arr[ptr]--;
			break;
		case '>':
			ptr++;
			break;
		case '<':
			ptr--;
			break;
		case '.':
			putchar(arr[ptr]);
			break;
		case ',':
			arr[ptr] = getchar();
			break;
		case '[':
			if (arr[ptr] == 0) {
				while (1) {
					ci++;
					if (prgm[ci] == '[') {
						skip_brackets++;
					} else
					if (prgm[ci] == ']') {
						if (skip_brackets == 0) {
							break;
						}
						skip_brackets--;
					}
				}
				break;
			}
			lstack[lstackp++] = ci;
			break;
		case ']':
			if (arr[ptr] == 0) {
				lstackp--;
				break;
			}
			ci = lstack[lstackp - 1];
			break;
		default: break;
	}
	ci++;
}

void step()
{
	int skip_brackets = 0;
	switch (prgm[ci]) {
		case '!':
			while (!dbg_handle());
			break;
			
		case '+':
			arr[ptr]++;
			break;

		case '-':
			arr[ptr]--;
			break;

		case '>':
			ptr++;
			if (ptr == arrS) {
				ptr--;
				if (lstackp != 0) ptr = lstack[--lstackp];
				break;
			}
			break;

		case '<':
			ptr--;
			if (ptr == -1) {
				ptr++;
				if (lstackp != 0) ci = lstack[--lstackp];
				break;
			}
			break;

		case '.':
			putchar(arr[ptr]);
			break;

		case ',':
			arr[ptr] = getchar();
			break;

		case '[':
			if (arr[ptr] == 0) {
				while (1) {
					ci++;
					if (prgm[ci] == '[') {
						skip_brackets++;
					} else
					if (prgm[ci] == ']') {
						if (skip_brackets == 0) {
							break;
						}
						skip_brackets--;
					}
				}
				break;
			}
			lstack[lstackp++] = ci;
			break;

		case ']':
			if (arr[ptr] == 0) {
				lstackp--;
				break;
			}
			ci = lstack[lstackp - 1];
			break;

		default: break;
	}
	ci++;
}

int main(int argc, char **argv)
{
	args = Args(argc, argv);

	std::ifstream file(args.infile_name);
	if (!file.is_open()) {
		return 1;
	}
	
	char c;
	while (file.get(c)) {
		prgm += c;
	}

	void (*stepf)() = step;
	if (args.stdbf) stepf = step_stdbf;

	if (!args.dbg) {
		while (ci != prgm.size()) {
			stepf();
			lpc++;
		}
		if (args.dbgend) while (!dbg_handle());
		return 0;
	}
	while (ci != prgm.size()) {
		while (!dbg_handle());
		stepf();
		lpc++;
	}
	if (args.dbgend) while (!dbg_handle());
}