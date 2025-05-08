#include "include/system/BankSystem.h"
#include "include/core/Customer.h"
#include "include/core/BankAccount.h"
#include "include/core/Transaction.h"

#include <iostream>
#include <exception>

int main()
{
    try
    {
        std::cout << "¥";
        // 1. 创建 BankSystem 类的一个实例
        MiniBanking::BankSystem bankSystem;

        // 2. 调用 run() 方法启动银行系统的应用程序循环
        bankSystem.run();
    }
    catch (const std::exception &e)
    {
        // 捕获在 BankSystem 初始化或运行期间可能抛出的标准异常
        std::cerr << "An unexpected error occurred: " << e.what() << std::endl;
        return 1; // 返回非零值表示程序异常终止
    }
    catch (...)
    {
        // 捕获所有其他类型的未知异常
        std::cerr << "An unknown error occurred." << std::endl;
        return 2; // 返回不同的非零值
    }

    return 0; // 返回 0 表示程序成功执行完毕
}
