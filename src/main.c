#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>

int main(int argc, char **argv)
{
	const struct option long_options[] = {
		{.name="lower_bound", .has_arg=required_argument, .flag=NULL, .val='l'},
		{.name="upper_bound", .has_arg=required_argument, .flag=NULL, .val='u'},
		{.name=NULL, .has_arg = 0, .flag=NULL, .val=0}
	};
	
	int lower_bound_check = 0, upper_bound_check = 0;
	int lower_bound, upper_bound;
	int opt;
	while ((opt = getopt_long(argc, argv, "", long_options, NULL)) != -1)
	{
		if (opt == 'l')
		{
			lower_bound_check = 1;
			lower_bound = atoi(optarg);
		}
		else if (opt == 'u')
		{
			upper_bound_check = 1;
			upper_bound = atoi(optarg);
		}
	}
	
	// Вывод
	if (lower_bound_check && upper_bound_check)
	{
		if (lower_bound <= upper_bound)
		{
			int i;
			for (i = lower_bound; i < upper_bound; ++i)
			{
				printf("%d ", i);
			}
			printf("%d\n", i);
			return 0;
		}
		else
		{
			fprintf(stderr, "The lower bound is greater than the upper bound.\n");
			return 1;
		}
	}
	else if (lower_bound_check || upper_bound_check)
	{
		if (!lower_bound_check)
		{
			fprintf(stderr, "Flag --lower_bound is missing.\n");
			return 1;
		}
		else
		{
			fprintf(stderr, "Flag --upper_bound is missing.\n");
			return 1;
		}
	}
	else
	{
		fprintf(stderr, "No flags found.\n");
		return 1;
	}
}