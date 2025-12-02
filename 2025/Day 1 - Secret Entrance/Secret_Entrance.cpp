#include "../../Common.h"

int main()
{
    std::ifstream in("input.txt");
    if (!in) return FILE_OPEN_FAILED;

    
    
    in.close();
    return 0;
}