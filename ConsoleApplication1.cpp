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


NODE* elem(char x)
{
	NODE* p=NULL;
	p = (NODE*)malloc(sizeof(NODE));
	p->info = x;
	p->next = NULL;
	p->prev = NULL;
	return p;
}



NODE* Add(NODE* head, char x, NODE** tail)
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

NODE* vvod(NODE* head, NODE** tail)
{
	char x;
	while (1) 
	{
		scanf(" %c", &x);
		if (x == '.') break;
		head = Add(head, x, tail);
	}
	return head;
}



NODE* zamena(NODE* head, char x)
{
	NODE* p; NODE* q;
	p = head;
	if (head->info == x)
	{
		q = elem('1');
		q->next = elem('2');
		q->next->prev = q;
		q->next->next = elem('3');
		q->next->next->prev = q->next;
		q->next->next->next = p->next;
		p->next->prev = q->next->next;
		free(p);
		head = q;
	}
	else
	{
		while (p)
		{
			if (p->info == x)
			{
				q = elem('1');
				q->prev = p->prev;
				p->prev->next = q;
				q->next = elem('2');
				q->next->prev = q;
				q->next->next = elem('3');
				q->next->next->prev = q->next;
				q->next->next->next = p->next;
				p->next->prev = q->next->next;
				free(p);
				p = q->next->next->next;
			}
			else
			{
				p = p->next;
			}
		}
	}
	return head;
}

void vivod(NODE* head)
{
	NODE* p = head;
	printf("Список: ");
	while (p != NULL)
	{
		printf("%c <-> ", p->info);
		p = p->next; // Переходим к следующему
	}
	printf("NULL\n");
}

typedef struct product
{
    char code[50];
    char* name;
    char* price;
    char* qty;
    char* adress;
    char* postav;
} product;

typedef struct spisok_productov // структура, состоящая из массива продуктов и его длины
{
    product* product;
    int length;
} massiv_productov;

massiv_productov* vvod(char* filename)
{
    FILE* f;
    product* prod;
    product* i;
    massiv_productov* massiv = (massiv_productov*)malloc(sizeof(massiv_productov));

    char temp_name[100];
    char temp_price[20];
    char temp_qty[20];
    char temp_adress[100];
    char temp_postav[100];

    int n = 10, k = 0;
    prod = (product*)malloc(n * sizeof(product));
    i = prod;

    if ((f = fopen(filename, "r")) == NULL)
    {
        printf("\n Файл не найден.");
        return NULL;
    }
    else
    {
        while (k < n && !feof(f))
        {
            fgets(i->code, sizeof(i->code), f);
            char* find = strchr(i->code, '\n');
            if (find)
            {
                *find = '\0';
            }

            fgets(temp_name, sizeof(temp_name), f);
            find = strchr(temp_name, '\n');
            if (find)
            {
                *find = '\0';
            }
            i->name = (char*)malloc((strlen(temp_name) + 1) * sizeof(char));
            strcpy(i->name, temp_name);

            fgets(temp_price, sizeof(temp_price), f);
            find = strchr(temp_price, '\n');
            if (find)
            {
                *find = '\0';
            }
            i->price = (char*)malloc((strlen(temp_price) + 1) * sizeof(char));
            strcpy(i->price, temp_price);

            fgets(temp_qty, sizeof(temp_qty), f);
            find = strchr(temp_qty, '\n');
            if (find)
            {
                *find = '\0';
            }
            i->qty = (char*)malloc((strlen(temp_qty) + 1) * sizeof(char));
            strcpy(i->qty, temp_qty);

            fgets(temp_adress, sizeof(temp_adress), f);
            find = strchr(temp_adress, '\n');
            if (find)
            {
                *find = '\0';
            }
            i->adress = (char*)malloc((strlen(temp_adress) + 1) * sizeof(char));
            strcpy(i->adress, temp_adress);

            fgets(temp_postav, sizeof(temp_postav), f);
            find = strchr(temp_postav, '\n');
            if (find)
            {
                *find = '\0';
            }
            i->postav = (char*)malloc((strlen(temp_postav) + 1) * sizeof(char));
            strcpy(i->postav, temp_postav);

            i++;
            k++;

            if (k >= n)
            {
                n += 10;
                prod = (product*)realloc(prod, n * sizeof(product));
                i = prod + k;
            }
        }
        massiv->product = prod;
        massiv->length = k;
        fclose(f);
        return massiv;
    }
}

void vivod_spiska(massiv_productov* massiv)
{
    int len = massiv->length;
    product* prod = massiv->product;
    product* i = prod;
    for (; i < prod + len; i++)
    {
        printf("%s %s %s %s %s %s", i->code, i->name, i->price, i->qty, i->adress, i->postav);
        printf("\n");
    }
}

void vivod_producta(massiv_productov* massiv, char* product_name)
{
    int len = massiv->length;
    product* prod = massiv->product;
    product* i = prod;
    for (; i < prod + len; i++)
    {
        if (strstr(i->name, product_name) && strlen(i->name) == strlen(product_name))
        {
            break;
        }
    }
    printf("Информация о продукте %s\n", product_name);
    printf("%s %s %s %s %s %s\n", i->code, i->name, i->price, i->qty, i->adress, i->postav);
}

int udalenie_tovara_postavshika(massiv_productov* massiv, char* postav_name)
{
    int len = massiv->length;
    product* prod = massiv->product;
    product* i = prod;
    product* j;

    for (; i < prod + len; i++)
    {
        if (strstr(i->postav, postav_name) && strlen(i->postav) == strlen(postav_name))
        {
            for (j = i; j < prod + len - 1; j++) // Исправлено: j < prod + len - 1, чтобы не выходить за границы
            {
                *j = *(j + 1);
            }
            i--;
            len--;
        }
    }
    massiv->length = len;
    massiv->product = (product*)realloc(prod, len * sizeof(product));

    vivod_spiska(massiv);
    return 1;
}

int zapis_file(FILE* file, massiv_productov* massiv)
{
    int len = massiv->length;
    product* prod = massiv->product;
    product* i;

    for (i = prod; i < prod + len; i++)
    {
        fprintf(file, "%s\n%s\n%s\n%s\n%s\n%s\n",
            i->code, i->name, i->price, i->qty, i->adress, i->postav);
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
    massiv_productov* massiv = NULL;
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
            massiv = vvod(filename);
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
            if (massiv)
            {
                vivod_producta(massiv, product_name);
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
            if (massiv)
            {
                udalenie_tovara_postavshika(massiv, postav_name);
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
            if (massiv)
            {
                vivod_spiska(massiv);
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
            if (massiv)
            {
                if ((file = fopen(filename, "w")) == NULL)
                {
                    printf("\n Ошибка открытия файла для записи.");
                }
                else
                {
                    zapis_file(file, massiv);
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