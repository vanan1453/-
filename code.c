#include <stdio.h>
#include <stdbool.h>

//制作一个功能函数，用于处理字符串的解码
//参数说明：str：接收的字符串；inside_brackets：标识是否在'['和']'之间；start：开始处理的位置；end：结束位置（用于多层级情况）
//返回值：无
//eg：输入"3[a2[c]]"，输出"accaccacc"
//eg：输入"2[abc]3[cd]ef"，输出"abcabccdcdcdef"
//eg：输入"10[a]"，输出"aaaaaaaaaa"
//作者：WML

void func(const char *str,bool inside_brackets,unsigned int start,unsigned int *end);//功能函数声明

int main(char *args[])  //主函数 
{
    char str[128]; //定义接收字符串的数组
    unsigned int end = 0; //定义一个结束位置的变量（用于标识多层级情况下的']'位置）

    gets(str); //接收字符串
    func(str,false,0,&end); //调用功能函数（false参数表示当前是最外层）

    return 0;
}

void func(const char *str,bool inside_brackets,unsigned int start,unsigned int *end) 
{
    unsigned int count = 0; //定义一个变量用于计算重复次数

    for(int i = start;str[i] != '\0';i++) 
    {
        if(str[i] >= '0' && str[i] <= '9')  //遇到数字
        {
            count = count * 10 + (str[i] - '0');    //计算重复次数
        }

        else if(str[i] == '[')  //遇到'['，标识需要重复的内容开始
        {
            for(;count > 0; count--)    //根据计算的重复次数进行循环
            {
                int j = i + 1;
                for(; str[j] != ']'; j++)   //处理'['和']'之间的内容
                {
                    if(str[j] >= '0' && str[j] <= '9')  //遇到数字，说明有嵌套
                    {
                        func(str, true, j,end); //递归调用函数，处理嵌套内容
                        j = *end;   //更新j的位置到嵌套内容的结束位置
                        break;
                    }
                    printf("%c",str[j]);    //输出当前字符
                }

                if(count -1 == 0)   //如果是最后一次循环，更新i的位置
                {
                    *end = j;   //更新嵌套内容结束位置（用于当前层向上一层传递）
                    i = j;  //更新i的位置到']'位置（仅作用于当前层）
                }    
            }   
        }

        else if(str[i] != ']')  //遇到非数字和非']'字符（不被指定次数，不在"[]"内的字母）
        {
            int k = i + 1;
            for(;str[k] != '\0';k++)    //寻找当前层级的上一层级']'位置
            {
                if(str[k] == ']')   //找到']'位置
                {
                    *end = k;   //确定当前层级的上一层级的结束位置
                    break;
                }
            }

            if(str[k] != '\0')  //如果找到了']'位置，说明当前字符在'['和']'之间
            {
                printf("%c",str[i]);
            }

            else if(inside_brackets == false)   //如果没找到']'位置，说明当前字符不在'['和']'之间（最外层的字母）
            {
                printf("%c",str[i]);    
            }
        }
    }
}

//代码结束