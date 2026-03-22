#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node
{
	char name[32];
	int value;
	struct Node* next;
} Node;


int uwu_Is_all_digits(char* str)
{
	if(*str == '\0')
	{
		return 0;
	}

	while(*str != '\0')
	{
		if('9' < *str || *str < '0')
		{
			return 0;
		}
		str++;
	}

	return 1;
}

int uwu_Is_it_valid_int(char* str)
{
	if(*str == '-')
	{
		return uwu_Is_all_digits(str+1);
	}
	return uwu_Is_all_digits(str);
}

void uwu_Cut_utf8(char* str)
{
	int i = 0, j = 0, j_last = 0;
	while(str[i] != '\0')
	{
		i++;
	}

	while(i > j)
	{
		if((str[j] & 0x80) == 0)
		{
			j += 1;
			j_last = 1;
		}
		else if((str[j] & 0xE0) == 0xC0)
		{
			j += 2;
			j_last = 2;
		}
		else if((str[j] & 0xF0) == 0xE0)
		{
			j += 3;
			j_last = 3;
		}
		else if((str[j] & 0xF8) == 0xF0)
		{
			j += 4;
			j_last = 4;
		}
	}
	if(i < j)
	{
		str[j - j_last] = '\0';
	}

}



void Insert_Node_at_Tail(Node** head)
{
	char name_buf[32];
	char temp[32];

	printf("input your name: (31byte max)\n");

	if(fgets(name_buf, sizeof(name_buf), stdin) == NULL)
	{
		return;
	}

	if(strchr(name_buf, '\n') != NULL)
	{
		name_buf[strcspn(name_buf, "\n")] = '\0';
	}

	else
	{
		while(getchar() != '\n');
	}

	uwu_Cut_utf8(name_buf);

	while(1)
	{
		printf("input your value: (4byte integer)\n");
		if(fgets(temp, sizeof(temp), stdin) == NULL)
		{
			return;
		}

		if(strchr(temp, '\n') != NULL)
		{
			temp[strcspn(temp, "\n")] = '\0';
		}
		else
		{
			while(getchar() != '\n');
		}
		
		if(uwu_Is_it_valid_int(temp))
		{
			break;
		}
		printf("Invalid input. Please try again.\n");
	}

	Node* new_node = malloc(sizeof(Node));

	if(new_node == NULL)
	{
		perror("malloc failed");
		return;
	}

	strcpy(new_node->name, name_buf);
	new_node->value = atoi(temp);
	new_node->next = NULL;

	if(*head == NULL)
	{
		*head = new_node;
	}
	else
	{
		Node* cur = *head;
		while(cur->next != NULL)
		{
			cur = cur->next;
		}
		cur->next = new_node;
	}

}


void Print_All_Entries(Node* head)
{
	Node* cur = head;
	while(cur != NULL)
	{
		printf("%s\n", cur->name);
		printf("%d\n", cur->value);
		cur = cur->next;
	}
}




int main(int argc, char** argv)
{
	Node* head = NULL;

	Insert_Node_at_Tail(&head);
	Insert_Node_at_Tail(&head);
	Insert_Node_at_Tail(&head);
	Insert_Node_at_Tail(&head);

	Print_All_Entries(head);
	return 0;
}
