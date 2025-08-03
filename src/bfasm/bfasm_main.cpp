#include "bfasm.hpp"
#include <delib/delib_files.hpp>
#include <delib/delib.hpp>

int main(int argc, char **argv)
{
	BFASM_mainArgs args(argc, argv);

	std::string text;
	try {
		text = de::files::get_file_text(args.infile_name);
	} catch (de::exception::FileNotBeOpened &err) {
		std::cerr << "Error: " << err.what() << std::endl;
		return 1;
	}

	std::string res_text = "";

	try {
		res_text = assembling(text, args.bfasm_args);
	} catch	(BFASMError &err) {
		std::cerr << "Error: " << err.what() << std::endl;
		return 1;
	}

	try {
		de::files::set_file_text(args.outfile_name, res_text);
	} catch (de::exception::FileNotBeOpened &err) {
		std::cerr << "Error: " << err.what() << std::endl;
		return 1;
	}

	return 0;
}