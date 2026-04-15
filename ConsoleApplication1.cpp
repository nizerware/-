#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <cstdlib>
#include <locale.h>
#include <limits.h>
#include <cstring>
#include <ctype.h>


typedef struct product
{
    char code[50];
    char* name;
    char* price;
    char* qty;
    char* adress;
    char* postav;
} product;

typedef struct NODE
{
    product* info;
    NODE* prev;
    NODE* next;

} NODE;


NODE* elem(product x)
{
NODE* p=NULL;
p = (NODE*)malloc(sizeof(NODE));
p->info = (product*)malloc(sizeof(product));
*(p->info) = x;
p->next = NULL;
p->prev = NULL;
return p;
}



NODE* Add(NODE* head, product x, NODE** tail)
{
NODE *p;
p = elem(x);
if (!head)
{
head = p;
(*tail) = p;
}
else
{
(*tail)->next = p;
p->prev = (*tail);
(*tail) = p;
}
return head;
}

NODE* vvod(char* filename, NODE** tail)
{
    FILE* f;
    NODE* head = NULL;
    *tail = NULL;

    char temp_code[50];
    char temp_name[100];
    char temp_price[20];
    char temp_qty[20];
    char temp_adress[100];
    char temp_postav[100];

    product prod;

    if ((f = fopen(filename, "r")) == NULL)
    {
        printf("\n Файл не найден.");
        return NULL;
    }
    else
    {
        while (!feof(f))
        {
            if (fgets(temp_code, sizeof(temp_code), f) == NULL) break;
            char* find = strchr(temp_code, '\n');
            if (find) *find = '\0';
            if (strlen(temp_code) == 0) break;
            strcpy(prod.code, temp_code);

            if (fgets(temp_name, sizeof(temp_name), f) == NULL) break;
            find = strchr(temp_name, '\n');
            if (find) *find = '\0';
            prod.name = (char*)malloc((strlen(temp_name) + 1) * sizeof(char));
            strcpy(prod.name, temp_name);

            if (fgets(temp_price, sizeof(temp_price), f) == NULL) break;
            find = strchr(temp_price, '\n');
            if (find) *find = '\0';
            prod.price = (char*)malloc((strlen(temp_price) + 1) * sizeof(char));
            strcpy(prod.price, temp_price);

            if (fgets(temp_qty, sizeof(temp_qty), f) == NULL) break;
            find = strchr(temp_qty, '\n');
            if (find) *find = '\0';
            prod.qty = (char*)malloc((strlen(temp_qty) + 1) * sizeof(char));
            strcpy(prod.qty, temp_qty);

            if (fgets(temp_adress, sizeof(temp_adress), f) == NULL) break;
            find = strchr(temp_adress, '\n');
            if (find) *find = '\0';
            prod.adress = (char*)malloc((strlen(temp_adress) + 1) * sizeof(char));
            strcpy(prod.adress, temp_adress);

            if (fgets(temp_postav, sizeof(temp_postav), f) == NULL) break;
            find = strchr(temp_postav, '\n');
            if (find) *find = '\0';
            prod.postav = (char*)malloc((strlen(temp_postav) + 1) * sizeof(char));
            strcpy(prod.postav, temp_postav);

            head = Add(head, prod, tail);
        }
        fclose(f);
        return head;
    }
}

void vivod_spiska(NODE* head)
{
    NODE* p = head;
    printf("Список товаров:\n");
    while (p != NULL)
    {
        printf("%s %s %s %s %s %s\n", 
               p->info->code, 
               p->info->name, 
               p->info->price, 
               p->info->qty, 
               p->info->adress, 
               p->info->postav);
        p = p->next;
    }
}

void vivod_producta(NODE* head, char* product_name)
{
    NODE* p = head;
    while (p != NULL)
    {
        if (strstr(p->info->name, product_name) && strlen(p->info->name) == strlen(product_name))
        {
            break;
        }
        p = p->next;
    }
    
    if (p != NULL)
    {
        printf("Информация о продукте %s\n", product_name);
        printf("%s %s %s %s %s %s\n", 
               p->info->code, 
               p->info->name, 
               p->info->price, 
               p->info->qty, 
               p->info->adress, 
               p->info->postav);
    }
    else
    {
        printf("Продукт %s не найден\n", product_name);
    }
}

NODE* udalenie_tovara_postavshika(NODE* head, NODE** tail, char* postav_name)
{
    NODE* p = head;
    NODE* next_node;
    
    while (p != NULL)
    {
        next_node = p->next;
        if (strstr(p->info->postav, postav_name) && strlen(p->info->postav) == strlen(postav_name))
        {
            if (p->prev)
            {
                p->prev->next = p->next;
            }
            else
            {
                head = p->next;
            }
            
            if (p->next)
            {
                p->next->prev = p->prev;
            }
            else
            {
                *tail = p->prev;
            }
            
            free(p->info->name);
            free(p->info->price);
            free(p->info->qty);
            free(p->info->adress);
            free(p->info->postav);
            free(p->info);
            free(p);
        }
        p = next_node;
    }
    
    vivod_spiska(head);
    return head;
}

int zapis_file(FILE* file, NODE* head)
{
    NODE* p = head;
    while (p != NULL)
    {
        fprintf(file, "%s\n%s\n%s\n%s\n%s\n%s\n",
            p->info->code, 
            p->info->name, 
            p->info->price, 
            p->info->qty, 
            p->info->adress, 
            p->info->postav);
        p = p->next;
    }
    fclose(file);
    return 1;
}

int main()
{
    system("chcp 65001");
    setlocale(LC_ALL, "Russian");

    char filename[100];
    char product_name[100];
    char postav_name[100];
    FILE* file;
    NODE* head = NULL;
    NODE* tail = NULL;
    int k;
    char* find;
    char buffer[100];

    do
    {
        printf("\n Меню");
        printf("\n 1. Чтение файла");
        printf("\n 2. Печать товара заданного наименования");
        printf("\n 3. Удаление продуктов заданного поставщика");
        printf("\n 4. Печать списка товаров");
        printf("\n 5. Запись в новый файл");
        printf("\n 0. Выход");
        printf("\n\n Введите номер пункта:");
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%d", &k);
        switch (k)
        {
        case 1:
        {
            printf("\n Введите имя файла:");
            fgets(filename, sizeof(filename), stdin);
            find = strchr(filename, '\n');
            if (find)
            {
                *find = '\0';
            }
            head = vvod(filename, &tail);
            break;
        }

        case 2:
        {
            printf("\n Введите наименование товара:\n");
            fgets(product_name, sizeof(product_name), stdin);
            find = strchr(product_name, '\n');
            if (find)
            {
                *find = '\0';
            }
            if (head)
            {
                vivod_producta(head, product_name);
            }
            else
            {
                printf("\n Список не найден\n");
            }
            break;
        }

        case 3:
        {
            printf("\n Введите имя поставщика:\n");
            fgets(postav_name, sizeof(postav_name), stdin);
            find = strchr(postav_name, '\n');
            if (find)
            {
                *find = '\0';
            }
            if (head)
            {
                head = udalenie_tovara_postavshika(head, &tail, postav_name);
            }
            else
            {
                printf("\n Cписок не найден\n");
            }
            break;
        }

        case 4:
        {
            printf("\n Список товаров:\n");
            if (head)
            {
                vivod_spiska(head);
            }
            else
            {
                printf("\n Список не найден\n");
            }
            break;
        }

        case 5:
        {
            printf("\n Введите имя файла\n");
            fgets(filename, sizeof(filename), stdin);
            find = strchr(filename, '\n');
            if (find)
            {
                *find = '\0';
            }
            if (head)
            {
                if ((file = fopen(filename, "w")) == NULL)
                {
                    printf("\n Ошибка открытия файла для записи.");
                }
                else
                {
                    zapis_file(file, head);
                    printf("\n Данные успешно записаны в файл.\n");
                }
            }
            else
            {
                printf("\n Cписок не найден\n");
            }
            break;
        }

        default:
            printf("\n Выберите верный пункт.\n");
        };

    } while (k != 0);

    return 0;
}
