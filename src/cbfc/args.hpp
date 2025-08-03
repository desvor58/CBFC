#pragma once

#include <cstring>
#include <delib/delib.hpp>

class Args
{
public:
	std::string infile_name = "";
	std::string outfile_name = "a.bf";
	bool 		noNLs = false;
	bool		asmstp = false;
	bool 		put_toks = false;

	#define blflg(flg, arg) if (!strcmp(argv[i], arg)) flg = true;

	const char *helpmsg = "-help - put this menu"
						  "-i (or first argument) - input file name (.c)"
						  "-o - output file name (.bf)"
						  "-S - stoping compiling on bfasm stage"
						  "-nonls - didnt put new line in ouput file between commands";


	Args() {}
	Args(int argc, char **argv)
	{
		for (int i = 1; i < argc; i++) {
			if (!strcmp(argv[i], "-i")) {
				infile_name = argv[++i];
			} else
			if (!strcmp(argv[i], "-o")) {
				outfile_name = argv[++i];
			} else
			blflg(noNLs, "-nonls") else
			blflg(asmstp, "-S") else
			blflg(put_toks, "-put-toks") else
			if (i == 1) {
				infile_name = argv[i];
			}
		}
	}
};