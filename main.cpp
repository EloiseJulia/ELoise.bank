#include "include/system/BankSystem.h" // 包含银行系统核心类的头文件

// 引入 BankSystem 成员变量所需类的完整定义
// Customer 用于 std::map<std::string, Customer> customers_;
#include "include/core/Customer.h"
// BankAccount 用于 std::map<std::string, std::unique_ptr<BankAccount>> accounts_;
// SavingsAccount 和 CheckingAccount 是 BankAccount 的派生类，但在 BankSystem 的成员中
// 只需要 BankAccount 的完整定义来管理 unique_ptr，所以只需要包含 BankAccount.h
#include "include/core/BankAccount.h"
// Transaction 用于 std::vector<Transaction> transactions_;
#include "include/core/Transaction.h"

#include <iostream>  // 用于输出潜在的错误信息
#include <exception> // 用于捕获标准异常

int main()
{
    try
    {
        // 1. 创建 BankSystem 类的一个实例
        //    BankSystem 的构造函数会进行必要的初始化 (例如，初始化随机数生成器)
        MiniBanking::BankSystem bankSystem;

        // 2. 调用 run() 方法启动银行系统的应用程序循环
        //    run() 方法将处理主菜单显示、用户交互和调用其他处理函数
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

    // 如果程序正常退出 run() 方法 (例如用户选择退出选项)
    return 0; // 返回 0 表示程序成功执行完毕
}
