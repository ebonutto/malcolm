#include "malcolm.h"

int main(int argc, char **argv)
{
	t_malcolm ctx;

	if (parse_args(&ctx.args, argc, argv) != 0)
		return (1);

	return (malcolm(&ctx));
}
