#include <stdio.h>
#include <stdlib.h>
#include <ctime>
#include <string.h>
#include <ctype.h>

struct ANIMAL {
	char id[10];
	char species[30];
	char type[10];
	char strDate[30];
	time_t create_date = NULL;
	ANIMAL *next;
};

ANIMAL *readFile(ANIMAL*[], char*);	//read data from file and create array of linked list
void saveData(ANIMAL*[], char*);	// save data into file
bool checkEmpty(ANIMAL*[]);	// check current database is empty or not
ANIMAL *createNode(ANIMAL*[], ANIMAL*, char*, char, int, char*); // last int is condition: 2=insert node from file
bool validation(ANIMAL*[], char[]);	// validate id so that id is unique
ANIMAL *deleteNode(ANIMAL*[]);	//delete node using id only
ANIMAL *removeNode (ANIMAL*[], char*, char*);
ANIMAL *update (ANIMAL*[]);
ANIMAL *updateNode (ANIMAL*[], char*, char*);
void displayNode(ANIMAL*[], char*, char*);	// display singly linked list returned by search()
ANIMAL *sort(ANIMAL*, char , char*);
ANIMAL *descSort(ANIMAL*, char*);
ANIMAL *ascSort(ANIMAL* , char*);
int calcNode(ANIMAL*);
ANIMAL *search(ANIMAL*[], char*, char*);	// search data and return in singly linked list
ANIMAL *copyNode(ANIMAL*);	// copy data into new node
ANIMAL *clearList(ANIMAL*[]);

int main() {
	char selection, filter, choice;
	char db[2];
	ANIMAL *animal[6] = {NULL, NULL, NULL, NULL, NULL, NULL};
	
	changeDB:
	// select database (BI or BM only)
	printf("Select database (BI / BM): ");
	scanf("%s", &db);
	fflush(stdin);
	if (!(strcmp(db, "BM")==0 || strcmp(db, "BI")==0)) {
		printf("No such database exists.\n");
		goto changeDB;
	}
	
	// read file
	if (strcmp(db, "BI")==0) *animal = readFile(animal, (char*)"BI");
	if (strcmp(db, "BM")==0) *animal = readFile(animal, (char*)"BM");
	// action on the array of linked list
	while(true) {
		printf("\nSelect your option: \n");
		printf("1.  Insert Data\n2.  Delete Data\n3.  Search & Display\n4.  Modify Data\n5.  Save Data\n6.  Change database\n7.  Exit\n");
		scanf(" %c", &selection);
		fflush(stdin);
		
		switch(selection) {
			case '1': {
				//insert
				char *type = NULL;
				
				y:
				// select animal type
				printf("\n1. Mamal\n2. Bird\n3. Reptile\n4. Amphibian\n5. Insect\n6. Unknown");
				printf("\nSelect Animal Type: ");
				fflush(stdin);
				scanf("%c", &choice);
				switch(choice) {
					case '1': {
						type = (char *)"mamal";
						break;
					}
					case '2': {
						type = (char *)"bird";
						break;
					}
					case '3': {
						type = (char *)"reptile";
						break;
					}
					case '4': {
						type = (char *)"amphibian";
						break;
					}
					case '5': {
						type = (char *)"insect";
						break;
					}
					case '6': {
						type = (char *)"unknown";
						break;
					}
					default: {
						printf("Invalid input.\n");
						choice = NULL;
						goto y;
						break;
					}
				}
				if (type == NULL) {
					fflush(stdin);
					goto y;
				}
				// create node (array_of_linked_list, temp_node, animal_type, num_of_array[], create_node_or_read_file, database)
				*animal = createNode(animal, NULL, type, choice-1, 1, db);
				break;
			}
		
			case '2': {
				//delete
				*animal = deleteNode(animal);
				break;
			}
		
			case '3': {
				//display
				char *keyword, *attribute = NULL;
				attrb:
				printf("\nSelect attribute to search: \n");
				printf("1.  By ID\n2.  By Species\n3.  By Type\n4.  By Create Date\n");
				fflush(stdin);
				scanf("%c", &choice);
				switch (choice) {
					case '1': {
						attribute = (char *)"id";
						break;
					}
					case '2': {
						attribute = (char *)"species";
						break;
					}
					case '3': {
						attribute = (char *)"type";
						break;
					}
					case '4': {
						attribute = (char *)"create_date";
						break;
					}
					default: {
						printf("No such an attribute.\n");
						goto attrb;
						break;
					}
				}
				if (choice == '4') {
					printf("Keywords (enter * to display all / format YYYY-MM-DD hh:mm:ss): ");
				} else {
					printf("Keywords (enter * to display all): ");
				}
				keyword = (char*)malloc(sizeof(char)*20);
				scanf(" %[^\n]s", keyword);
				fflush(stdin);
				displayNode(animal, attribute, keyword);
				free(keyword);
				break;
			}
		
			case '4': {
				//modify
				*animal = update(animal);
				break;
			}
		
				case '5': {
				saveData(animal, db);
				if (strcmp(db, "BI")==0) *animal = readFile(animal, (char*)"BI");
				if (strcmp(db, "BM")==0) *animal = readFile(animal, (char*)"BM");
				break;
			}
		
			case '6': {
				*animal = clearList(animal);
				goto changeDB;
				break;
			}
		
			case '7': {
				return 0;
			}
		
			default: {
				break;
			}
		}
		//fflush(stdin);
	}
	
	return 0;
}

ANIMAL *readFile(ANIMAL *animal[], char* db) {
	FILE *file;
	ANIMAL *temp;
	char data[180], date[20];
	char i;
	
	if (strcmp(db, (char*)"BI")==0) {
		file = fopen("dataBI.txt", "r");
	}
	if (strcmp(db, (char*)"BM")==0) {
		file = fopen("dataBM.txt", "r");
	}
	if (file != NULL) {
		while (fgets(data, 255, file)) {
			temp = (ANIMAL*)malloc(sizeof(ANIMAL));
			char *token = strtok(data, "|");
			if (token == NULL) break;
			strcpy(temp->id, token);
			
			token = strtok(NULL, "|");
			strcpy(temp->species, token);
			
			token = strtok(NULL, "|");
			strcpy(temp->type, token);
			if (strcmp(temp->type, "mamal") == 0)	i = '0';
			if (strcmp(temp->type, "bird") == 0)		i = '1';
			if (strcmp(temp->type, "reptile") == 0) 	i = '2';
			if (strcmp(temp->type, "amphibian") == 0)i = '3';
			if (strcmp(temp->type, "insect") == 0)	i = '4';
			if (strcmp(temp->type, "unknown") == 0)	i = '5';
			token = strtok(NULL, "|");
			strcpy(temp->strDate, token);
			
			token = strtok(NULL, "|");
			strcpy(date, token);

			temp->create_date = atoi(date);
			token = strtok(NULL, "|");
			*animal = createNode(animal, temp ,temp->type, i, 2, db);
		}
	} else {
		printf("No data found\n");
	}
	fclose(file);

	return *animal;
}

void saveData(ANIMAL *animal[], char *db) {
	FILE *file;
	int i = 0;
	char *type[6];
	
	if (checkEmpty(animal)) {
		if (strcmp(db, (char*)"BI")==0) {
			file = fopen("dataBI.txt", "w");
		} else {
			file = fopen("dataBM.txt", "w");
		}
		for (int i=0; i<6; i++) {
			while (animal[i]->id != NULL) {
				fprintf(file, "%s|%s|%s|%s|%ld\n", animal[i]->id, animal[i]->species, animal[i]->type, 
					animal[i]->strDate, animal[i]->create_date);
				animal[i] = animal[i]->next;
			}
		}	
	fclose(file);
	}
}

bool checkEmpty(ANIMAL *animal[]) {
	for (int i=0; i<6; i++) {
		if (animal[i] != NULL) {
			return true;
		}
	}
	return false;
}

ANIMAL *createNode(ANIMAL *animal[], ANIMAL *temp, char *type, char arr, int condition, char* db) {
	char buff[20], id[10], species[50];
	time_t now = time(NULL);
	ANIMAL *newNode;
	int i = arr-'0';
	
	newNode = (ANIMAL*)malloc(sizeof(ANIMAL));
	if (condition == 2) {
		newNode = temp;
		newNode->next = NULL;
		if (animal[i] != NULL) {
			newNode->next = animal[i];
		}
		animal[i] = newNode;
		return *animal;
	}
	
	newNode->create_date = now;
	strftime(buff, 20, "%Y-%m-%d %H:%M:%S", localtime(&now));
	strcpy(newNode->strDate, buff);

	insert_id:
	printf("\nEnter Animal ID: ");
	scanf(" %[^\n]s", &id);
	if (!validation(animal, id)) {
		goto insert_id;
	}
	strcpy(newNode->id, id);

	printf("Enter Animal Species: ");
	scanf(" %[^\n]s", &species);
	strcpy(newNode->species, species);
	strcpy(newNode->type, type);
	newNode->next = NULL;
	printf("%s\n", newNode->id);
	
	if (animal[i] != NULL) {
		newNode->next = animal[i];
	}
	
	animal[i] = newNode;
	return *animal;

}

bool validation (ANIMAL *animal[], char id[10]) {
	//check same ID
	ANIMAL* curr = NULL;
	int i = 0;
	
	curr = animal[i];
	
	for(i=0; i<6; i++) {
		while(curr->id!=NULL) {
			if(strcmp(id, curr->id) == 0) {
				printf("\nNo duplicate ID allowed.\n");
				return false;
			}
			curr = curr->next;
		}
		curr = animal[i];
	}
	return true;
}

ANIMAL *deleteNode (ANIMAL *animal[]) {
	char id2[30];
	char id[30], *attribute;
	char choice;
	
	printf("Select attribute to delete:\n");
	printf("1.  By ID\n2.  By Species\n3.  By Type\n4.  By Create Date\n");
	fflush(stdin);
	scanf("%c", &choice);
	switch (choice) {
		case '1': {
			displayNode(animal, (char*)"id", (char*)"*");
			printf("\nType animal's ID to delete: ");
			fflush(stdin);
			scanf("%[^\n]s", &id2);
			fflush(stdin);
			strcpy(id, (char*)id2);
			attribute = (char*)"id";
			*animal = removeNode(animal, attribute, id);
			break;
		}
		
		case '2': {
			displayNode(animal, (char*)"id", (char*)"*");
			printf("\nType animal's species to delete: ");
			fflush(stdin);
			scanf(" %[^\n]s", &id2);
			fflush(stdin);
			strcpy(id, id2);
			attribute = (char*)"species";
			*animal = removeNode(animal, attribute, id);
			break;
		}
		
		case '3': {
			displayNode(animal, (char*)"id", (char*)"*");
			printf("\nType animal's type to delete: ");
			fflush(stdin);
			scanf(" %[^\n]s", &id2);
			fflush(stdin);
			strcpy(id, id2);
			attribute = (char*)"type";
			*animal = removeNode(animal, attribute, id);
			break;
		}
		
		case '4': {
			displayNode(animal, (char*)"id", (char*)"*");
			printf("\nType animal's date to delete (YYYY-MM-DD hh:mm:ss): ");
			fflush(stdin);
			scanf(" %[^\n]s", &id2);
			fflush(stdin);
			strcpy(id, id2);
			attribute = (char*)"create_date";
			*animal = removeNode(animal, attribute, id);
			break;
		}
		
		default: {
			
			break;
		}
	}
	return *animal;
}

ANIMAL *removeNode (ANIMAL *animal[], char *attribute, char *id) {
	ANIMAL *cur, *prev, *del;
	
	for (int i=0; i<6; i++) {
		cur = animal[i];
		prev = animal[i];

		if (strcmp(attribute, "id") == 0) {
			printf("%s\n", id);
			while(cur != NULL) {
				if (strcmp(cur->id, id)!= 0) {
					prev = cur;
					cur = cur->next;
					printf("next\n");
				} else {
					if (cur == animal[i]) {
						del = animal[i];
						printf("del: %s\n", del->id);
						animal[i] = animal[i]->next;
						cur = animal[i];
						prev = cur;
					} else {
						del = cur;
						printf("del: %s\n", del->id);
						cur = cur->next;
						prev->next = cur;
					}
					free(del);
				}
			}
		} else if (strcmp(attribute, "type") == 0) {
			printf("%s\n", id);
			while(cur != NULL) {
				if (strcmp(cur->type, id)!= 0) {
					prev = cur;
					cur = cur->next;
					printf("next\n");
				} else {
					if (cur == animal[i]) {
						del = animal[i];
						printf("del: %s\n", del->id);
						animal[i] = animal[i]->next;
						cur = animal[i];
						prev = cur;
					} else {
						del = cur;
						printf("del: %s\n", del->id);
						cur = cur->next;
						prev->next = cur;
					}
					free(del);
				}
			}
		} else if (strcmp(attribute, "species") == 0) {
			printf("%s\n", id);
			while(cur != NULL) {
				if (strcmp(cur->species, id)!= 0) {
					prev = cur;
					cur = cur->next;
					printf("next\n");
				} else {
					if (cur == animal[i]) {
						del = animal[i];
						printf("del: %s\n", del->id);
						animal[i] = animal[i]->next;
						cur = animal[i];
						prev = cur;
					} else {
						del = cur;
						printf("del: %s\n", del->id);
						cur = cur->next;
						prev->next = cur;
					}
					free(del);
				}
			}
		} else if (strcmp(attribute, "create_date") == 0) {
			printf("%s\n", id);
			while(cur != NULL) {
				if (strcmp(cur->strDate, id)!= 0) {
					prev = cur;
					cur = cur->next;
					printf("next\n");
				} else {
					if (cur == animal[i]) {
						del = animal[i];
						printf("del: %s\n", del->id);
						animal[i] = animal[i]->next;
						cur = animal[i];
						prev = cur;
					} else {
						del = cur;
						printf("del: %s\n", del->id);
						cur = cur->next;
						prev->next = cur;
					}
					free(del);
				}
			}
		}
	}
	return *animal;
}

ANIMAL *update (ANIMAL *animal[]) {
	char id2[30];
	char id[30], *attribute;
	char choice;
	
	printf("Select attribute to update:\n");
	printf("1.  By ID\n2.  By Species\n3.  By Type\n");
	fflush(stdin);
	scanf("%c", &choice);
	switch (choice) {
		case '1': {
			displayNode(animal, (char*)"id", (char*)"*");
			printf("\nType animal's ID to update: ");
			fflush(stdin);
			scanf("%[^\n]s", &id2);
			fflush(stdin);
			strcpy(id, (char*)id2);
			attribute = (char*)"id";
			*animal = updateNode(animal, attribute, id);
			break;
		}
		
		case '2': {
			displayNode(animal, (char*)"id", (char*)"*");
			printf("\nType animal's species to update: ");
			fflush(stdin);
			scanf(" %[^\n]s", &id2);
			fflush(stdin);
			strcpy(id, id2);
			attribute = (char*)"species";
			*animal = updateNode(animal, attribute, id);
			break;
		}
		
		case '3': {
			displayNode(animal, (char*)"id", (char*)"*");
			printf("\nType animal's type to update: ");
			fflush(stdin);
			scanf(" %[^\n]s", &id2);
			fflush(stdin);
			strcpy(id, id2);
			attribute = (char*)"type";
			*animal = updateNode(animal, attribute, id);
			break;
		}
		
		default: {
			
			break;
		}
	}
	return *animal;
}

ANIMAL *updateNode (ANIMAL *animal[], char *attribute, char *id) {
	ANIMAL *cur;
	char type[20], species[20];
	
	
	printf("Update animal type: ");
	scanf(" %[^\n]s", &type);
	fflush(stdin);
	printf("Update animal species: ");
	scanf(" %[^\n]s", &species);
	for (int i=0; i<6; i++) {
		cur = animal[i];
		printf("%s\n", type);
		printf("%s\n", species);

		if (strcmp(attribute, "id") == 0) {
			while (cur != NULL) {
				printf("next\n");
				if (strcmp(cur->id, id) == 0) {
					printf("found\n");
					strcpy(cur->type, type);
					strcpy(cur->species, species);
				}
				cur = cur->next;
			}
		} else if (strcmp(attribute, "type") == 0) {
			while (cur != NULL) {
				if (strcmp(cur->type, id) == 0) {
					strcpy(cur->type, type);
					strcpy(cur->species, species);
				}
				cur = cur->next;
			}
		} else if (strcmp(attribute, "species") == 0) {
			while (cur != NULL) {
				if (strcmp(cur->species, id) == 0) {
					strcpy(cur->type, type);
					strcpy(cur->species, species);
				}
				cur = cur->next;
			}
		} else if (strcmp(attribute, "create_date") == 0) {
			while (cur != NULL) {
				if (strcmp(cur->strDate, id) == 0) {
					strcpy(cur->type, type);
					strcpy(cur->species, species);
				}
				cur = cur->next;
			}
		}
	}
	return *animal;	
}

void displayNode(ANIMAL *animal[], char* attribute, char *keyword) {
	ANIMAL *cur;
	int index = 1;
	char asc;
	
	// time_t now = time(NULL);
	cur = search(animal, attribute, keyword);
	// time_t now2 = time(NULL);
	printf("Ascending / Descending (1/0): ");
	scanf(" %c", &asc);
	cur = sort(cur, asc, attribute);
	// asending
	// sort
	printf("\n%s\t %-10s\t %-30s\t %-30s\t %-30s\t\n", "No.", "ID.", "Type", "Species", "Create Date");
	for (int i=0; i<6; i++) {
		while(cur->id != NULL) {
			printf("\n%d\t %-10s\t %-30s\t %-30s\t %-30s\t\n", index, cur->id, cur->type, cur->species, cur->strDate);
			index++;
			cur = cur->next;
		}
	}
}

ANIMAL *search(ANIMAL *animal[], char *attribute, char *keyword) {
	ANIMAL *head = NULL, *tail = NULL, *cur, *prev, *temp;
	char *buffer;
	for (int i=0; i<6; i++) {
		cur = animal[i];
		while (cur != NULL) {
			if (head == NULL) {
				head = copyNode(cur);
				tail = head;
			} else {
				temp = copyNode(cur);
				tail->next = temp;
				tail = temp;
			}
			cur = cur->next;
		}
	}
	cur = head;
	prev = head;
	if (strcmp(keyword, "*")==0) {
		return head;
	}
	while (cur != NULL) {
		if (strcmp(attribute, "id") == 0) 				buffer = cur->id;
		else if (strcmp(attribute, "type") == 0) 		buffer = cur->type;
		else if (strcmp(attribute, "species") == 0) 	buffer = cur->species;
		else if (strcmp(attribute, "create_date") == 0) buffer = cur->strDate;

		if (strstr(buffer, keyword) == NULL) {
			if (cur == head) {
				head = head->next;
				cur = cur->next;
				prev = cur;
			} else {
				cur = cur->next;
				prev->next = cur;
			}
		} else {
			if (cur != prev) {
				prev = cur;
			}	
			cur = cur->next;
		}
	}
	tail = cur;
	temp = head;

	return head;
}

ANIMAL *sort(ANIMAL *head, char asc, char *attribute) {
	if ((asc == '0') || (asc == '1')) {
		if (asc == '0') {	// desc
			clock_t t;
			t = clock();
			head = descSort(head, attribute);
			t = clock()- t;
			long double time_taken = ((long double)t)/CLOCKS_PER_SEC;
			printf("descending bubble sort took %f seconds to execute \n", time_taken);
		} else {						//asc
			clock_t t;
			t = clock();
			head = ascSort(head, attribute);
			t = clock()- t;
			long double time_taken = ((long double)t)/CLOCKS_PER_SEC;
			printf("ascending bubble sort took %lf seconds to execute \n", time_taken);
		}
	} else {
		printf("Invalid sortation \n");
	}
	return head;
}

ANIMAL *descSort(ANIMAL *head, char *attribute) {
	ANIMAL *cur, *curNext, *prev, *temp;
	char *buffer, *buffer2;
	int i = calcNode(head);

	for (int j = 0; j < i; j++) {
		cur = head;
		prev = head;
		while (cur->next != NULL) {
			if (strcmp(attribute, "id") == 0) {
				buffer = cur->id;
				buffer2 = cur->next->id;
			} else if (strcmp(attribute, "type") == 0) {
				buffer = cur->type;
				buffer2 = cur->next->type;
			} else if (strcmp(attribute, "species") == 0) {
				buffer = cur->species;
				buffer2 = cur->next->species;
			} else if (strcmp(attribute, "create_date") == 0) {
				buffer = cur->strDate;
				buffer2 = cur->next->strDate;
			}
			
			curNext = cur->next;
			if (strcmp(buffer, buffer2) < 0) {
				cur->next = curNext->next;
				curNext->next = cur;
				if (cur == head) {
					head = curNext;
					prev = head;
				} else {
					prev->next = curNext;
					prev = prev->next;
				}
			} else {
				if (cur == head) {
					cur = cur->next;
				} else {
					prev = prev->next;
					cur = prev->next;
				}
			}
		}
	}
	return head;
}

ANIMAL *ascSort(ANIMAL *head, char *attribute) {
	ANIMAL *cur, *curNext, *prev, *temp;
	char *buffer, *buffer2;
	int i = calcNode(head);

	for (int j = 0; j < i; j++) {
		cur = head;
		prev = head;
		while (cur->next != NULL) {
			if (strcmp(attribute, "id") == 0) {
				buffer = cur->id;
				buffer2 = cur->next->id;
			} else if (strcmp(attribute, "type") == 0) {
				buffer = cur->type;
				buffer2 = cur->next->type;
			} else if (strcmp(attribute, "species") == 0) {
				buffer = cur->species;
				buffer2 = cur->next->species;
			} else if (strcmp(attribute, "create_date") == 0) {
				buffer = cur->strDate;
				buffer2 = cur->next->strDate;
			}
			
			curNext = cur->next;
			if (strcmp(buffer, buffer2) > 0) {
				cur->next = curNext->next;
				curNext->next = cur;
				if (cur == head) {
					head = curNext;
					prev = head;
				} else {
					prev->next = curNext;
					prev = prev->next;
				}
			} else {
				if (cur == head) {
					cur = cur->next;
				} else {
					prev = prev->next;
					cur = prev->next;
				}
			}
		}
	}
	return head;
}

int calcNode(ANIMAL *head) {
	int i = 0;
	while (head != NULL) {
		i++;
		head = head->next;
	}
	return i;
}

ANIMAL *copyNode(ANIMAL *cur) {
	ANIMAL *node;
	char *buffer;
	time_t t= cur->create_date;
	
	node = (ANIMAL*)malloc(sizeof(ANIMAL));
	
	node->create_date = t;
	strcpy(node->id, cur->id);
	strcpy(node->type, cur->type);
	strcpy(node->species, cur->species);
	strcpy(node->strDate, cur->strDate);
	node->next = NULL;
	return node;
}

ANIMAL *clearList(ANIMAL *animal[]) {
	// free the array of linked list when changing database
	for (int i=0; i<6; i++) {
		while (animal[i] != NULL) {
			ANIMAL *temp;
			temp = animal[i];
			animal[i] = animal[i]->next;
			free(temp);
		}
	}
}
