#pragma once

#include <cstring>
#include <delib/delib.hpp>

struct BFASMArgs
{
	bool NLs = true;
};

class BFASM_mainArgs
{
public:
	BFASMArgs bfasm_args;
	std::string infile_name;
	std::string outfile_name;

	const char *helpmsg = "-help - put this menu"
						  "-i (or first argument) - input file name (.asm)"
						  "-o - output file name (.bf)"
						  "-nonls - didnt put new line in ouput file between commands";


	BFASM_mainArgs(int argc, char **argv)
	{
		bfasm_args.NLs = true;

		for (int i = 1; i < argc; i++) {
			if (!strcmp(argv[i], "-i")) {
				infile_name = argv[++i];
			} else
			if (!strcmp(argv[i], "-o")) {
				outfile_name = argv[++i];
			} else
			if (!strcmp(argv[i], "-nonls")) {
				bfasm_args.NLs = false;
			} else
			if (i == 1) {
				infile_name = argv[i];
			}
		}
	}
};