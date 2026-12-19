#include "malcolm.h"

int main(int argc, char **argv)
{
	t_malcolm ctx;

	if (parse_args(&ctx.args, argc, argv))
		return (1);
	if (ctx.args.flags & FLAG_HELP) {
		print_help();
		return (0);
	}

	return (malcolm(&ctx));
}
