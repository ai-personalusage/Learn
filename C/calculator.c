#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void printMenu() {
    printf("\n========== 计算器程序 ==========\n");
    printf("1. 加法 (+)\n");
    printf("2. 减法 (-)\n");
    printf("3. 乘法 (*)\n");
    printf("4. 除法 (/)\n");
    printf("5. 平方根 (sqrt)\n");
    printf("6. 幂运算 (^)\n");
    printf("0. 退出\n");
    printf("================================\n");
    printf("请选择操作: ");
}

int main() {
    int choice;
    double num1, num2, result;

    while (1) {
        printMenu();
        scanf("%d", &choice);

        if (choice == 0) {
            printf("感谢使用，再见！\n");
            break;
        }

        switch (choice) {
            case 1: // 加法
                printf("请输入两个数字: ");
                scanf("%lf %lf", &num1, &num2);
                result = num1 + num2;
                printf("结果: %.2f + %.2f = %.2f\n", num1, num2, result);
                break;

            case 2: // 减法
                printf("请输入两个数字: ");
                scanf("%lf %lf", &num1, &num2);
                result = num1 - num2;
                printf("结果: %.2f - %.2f = %.2f\n", num1, num2, result);
                break;

            case 3: // 乘法
                printf("请输入两个数字: ");
                scanf("%lf %lf", &num1, &num2);
                result = num1 * num2;
                printf("结果: %.2f * %.2f = %.2f\n", num1, num2, result);
                break;

            case 4: // 除法
                printf("请输入两个数字: ");
                scanf("%lf %lf", &num1, &num2);
                if (num2 == 0) {
                    printf("错误: 除数不能为零！\n");
                } else {
                    result = num1 / num2;
                    printf("结果: %.2f / %.2f = %.2f\n", num1, num2, result);
                }
                break;

            case 5: // 平方根
                printf("请输入一个数字: ");
                scanf("%lf", &num1);
                if (num1 < 0) {
                    printf("错误: 不能计算负数的平方根！\n");
                } else {
                    result = sqrt(num1);
                    printf("结果: sqrt(%.2f) = %.2f\n", num1, result);
                }
                break;

            case 6: // 幂运算
                printf("请输入底数和指数: ");
                scanf("%lf %lf", &num1, &num2);
                result = pow(num1, num2);
                printf("结果: %.2f ^ %.2f = %.2f\n", num1, num2, result);
                break;

            default:
                printf("无效的选择，请重新输入！\n");
        }
    }

    return 0;
}
