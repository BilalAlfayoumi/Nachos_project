#include "syscall.h"

void add_nums(void* arg) {
    int* nums = (int*)arg;
    int result = nums[0] + nums[1];
    PutInt(result);
    ThreadExit();
}

int main() {
    PutString("Testing: ");
    int nums[2] = {2, 3};
    ThreadCreate(add_nums, (void*)nums);
    PutString(" - Done");
    ThreadExit();
    return 0;
}
