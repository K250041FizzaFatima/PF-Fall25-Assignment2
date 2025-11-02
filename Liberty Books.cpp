#include<stdio.h>
#include<string.h>

  void Addbook(int isbns[], char titles[][50], float prices[], int quantities[], int *count);
  void ProcessSale(int isbns[], char titles[][50], int quantities[], int count);
  void GenerateLowStockReport(int isbns[], char titles[][50], int quantities[], int count);
  
int main()
{
	int isbns[100];
    char titles[100][50];
    float prices[100];
    int quantities[100];
    int count=0;
    
    int menu;
    
    while(1){
    printf("\n===== Liberty Books Inventory System =====\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your option: ");
        scanf("%d", &menu);
    
    switch(menu)
    {
    	case 1:
    	 Addbook(isbns, titles, prices, quantities, &count);
			break;
		
		case 2:
		ProcessSale(isbns, titles, quantities, count);
			break;
			
		case 3:
	    GenerateLowStockReport(isbns, titles, quantities, count);
			break;
			
		case 4:
			printf("Exiting Program\n");
			return 0;
			
			default:
				printf("Invalid option\n");
			}
		}
		}
		void Addbook(int isbns[], char titles[][50], float prices[], int quantities[], int *count)
		{
			printf("Enter ISBN: ");
			scanf("%d", &isbns[*count]);
			printf("Enter title: ");
			scanf(" %[^\n]", titles[*count]);
            printf("Enter quantity: ");
            scanf("%d", &quantities[*count]);
            printf("Enter price: ");
            scanf("%f", &prices[*count]);
            (*count)++;
            printf("Book added\n");
			}
       void ProcessSale(int isbns[], char titles[][50], int quantities[], int count)
  {
  	int qty, isbn;
  	printf("Enter ISBN to sell: ");
    scanf("%d", &isbn);
    printf("Enter quantity to sell: ");
    scanf("%d", &qty);
  	for(int i=0; i<count; i++){
  	if(isbns[i]==isbn){
  		if (quantities[i]>=qty){
  			quantities[i]-=qty;
  			printf("Sales done! Remaining:%d\n", quantities[i]);
		  }
		  else{
		  	printf("Not enough stock: %d\n", quantities[i]);
		  	}
			  return;	  	
	  }
  }
  printf("Book not found\n");
}
  void GenerateLowStockReport(int isbns[], char titles[][50], int quantities[], int count)
  {
  	printf("Low stock books (<=5)\n");
  	for(int i=0; i<count; i++){
  	if(quantities[i]<=5){
  		printf("ISBN: %d, Title: %s, Qty: %d\n", isbns[i], titles[i], quantities[i]); }
	  }
  }
  
		
		

