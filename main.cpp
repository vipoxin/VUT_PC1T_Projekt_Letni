#include <map>
#include <stdlib.h>
#include <string>

int g(int a)
{
        return a + 1;
}

int main()
{
        std::map<std::string, int (*)(int a)> a;
        a["lol"] = g;
        printf("\n Value: %d", a["lol"](12));
}
