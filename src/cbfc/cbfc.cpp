#include <iostream>
#include <delib/delib.hpp>
#include <delib/delib_files.hpp>
#include "args.hpp"

#include "tokenizer.hpp"
#include "codegen.hpp"

int main(int argc, char **argv)
{
	Args args(argc, argv);

	std::string src_text = de::files::get_file_text(args.infile_name);

	Tokenizer tokenizer(args, src_text);
	std::vector<Token> toks = tokenizer.tokenization();

	if (args.put_toks) {
		for (Token tok : toks) {
			std::cout << tok << std::endl;
		}
	}

	CodeGenerator codegen(args, toks);
	std::string asm_text = codegen.generate();

	if (args.asmstp) {
		std::ofstream ofile("a.s");
		ofile << asm_text;
		ofile.close();
		return 0;
	}

	std::ofstream ofile(args.outfile_name);

	try {
		std::string res_text = assembling(asm_text, BFASMArgs{true});
	} catch (BFASMError &e) {
		std::cerr << "assembler error: " << e.what() << std::endl;
	}

	ofile << res_text;
	ofile.close();
}