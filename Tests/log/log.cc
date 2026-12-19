/* log.cc */
#define a1_log_target a1test
#include <a1/core/log.hpp>
#undef a1_log_target

int main()
{
	int a = 0;
	a1_log("this is info message, 1 + 1 = ", a);
	a1_err_log("this is error message, 2 - 1 = ", a);
	return 0;
}


