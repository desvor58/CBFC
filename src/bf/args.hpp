#pragma once

#include <cstring>
#include <string>

class Args
{
public:
	const char *helpmsg = "BF form Desvor (created for BFASM)"
						  "-help - put this menu"
						  "-i <name> (or first argument) - input file name (.bf)"
						  "-stdbf - interprite file as standart brainfuck"
						  "-dbgend - call dbg_handler when programm ending";

	std::string infile_name = "";
	bool		dbg    = false;
	bool		nodbgp = false;
	bool 		stdbf  = false;
	bool 		dbgend = false;

	#define blflg(flg, arg) if (!strcmp(argv[i], arg)) flg = true;

	Args() {}
	Args(int argc, char **argv)
	{
		for (int i = 1; i < argc; i++) {
			if (!strcmp(argv[i], "-i")) {
				infile_name = argv[++i];
			} else
			blflg(dbg, "-dbg") else
			blflg(nodbgp, "-nodbgp") else
			blflg(stdbf, "-stdbf") else
			blflg(dbgend, "-dbgend") else
			if (i == 1) {
				infile_name = argv[i];
			}
		}
	}
};