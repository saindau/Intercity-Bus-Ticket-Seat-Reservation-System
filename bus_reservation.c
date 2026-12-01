#include <stdio.h>
#include <string.h>
#define R 20
#define B 100

int id[R]={101,102,103,104}, av[R]={40,36,40,40};
int sold[R]={0}, rc=4;
char from[R][30]={"Dhaka","Dhaka","Chattogram","Sylhet"};
char to[R][30]={"Chattogram","Cox_Bazar","Sylhet","Dhaka"};
char time[R][15]={"08:00_AM","10:30_PM","07:15_AM","03:00_PM"};
float fare[R]={650,1100,750,600};

int bid[B],rid[B],seat[B],active[B],bc=0;
char name[B][40],phone[B][20];
float cost[B];

int find(int x){
    for(int i=0;i<rc;i++)
        if(id[i]==x)return i;
    return -1;
}

void show(){
    printf("\nID   From          To            Time       Fare   Seats\n");
    for(int i=0;i<rc;i++)
        printf("%d  %-13s %-13s %-10s %.0f   %d\n",
        id[i],from[i],to[i],time[i],fare[i],av[i]);
}

void add(){
    int x;
    if(rc==R){printf("Route limit reached!\n");return;}
    printf("Route ID: ");scanf("%d",&x);
    if(find(x)!=-1){printf("ID exists!\n");return;}

    id[rc]=x;
    printf("Boarding: ");scanf("%29s",from[rc]);
    printf("Destination: ");scanf("%29s",to[rc]);
    printf("Departure time: ");scanf("%14s",time[rc]);
    printf("Fare: ");scanf("%f",&fare[rc]);
    printf("Seats: ");scanf("%d",&av[rc]);

    if(av[rc]<=0||fare[rc]<0){
        printf("Invalid input!\n");return;
    }
    rc++;
    printf("Route added!\n");
}

void search(){
    int c,x,found=0;
    printf("1. Route ID  2. Boarding & Destination: ");
    scanf("%d",&c);

    if(c==1){
        printf("Route ID: ");scanf("%d",&x);
        int i=find(x);
        if(i==-1)printf("Not found!\n");
        else printf("%s -> %s | %s | %.0f BDT | %d seats\n",
        from[i],to[i],time[i],fare[i],av[i]);
    }
    else if(c==2){
        char b[30],d[30];
        printf("Boarding: ");scanf("%29s",b);
        printf("Destination: ");scanf("%29s",d);

        for(int i=0;i<rc;i++)
            if(!strcmp(from[i],b)&&!strcmp(to[i],d)){
                printf("%d | %s -> %s | %s | %.0f BDT | %d seats\n",
                id[i],from[i],to[i],time[i],fare[i],av[i]);
                found=1;
            }
        if(!found)printf("No route found!\n");
    }
    else printf("Invalid choice!\n");
}

void sort(){
    int order;
    printf("1. Low to High  2. High to Low: ");
    scanf("%d",&order);
    if(order!=1&&order!=2){printf("Invalid choice!\n");return;}

    for(int i=0;i<rc-1;i++)
    for(int j=0;j<rc-i-1;j++)
    if((order==1&&fare[j]>fare[j+1])||
       (order==2&&fare[j]<fare[j+1])){
        float f=fare[j];fare[j]=fare[j+1];fare[j+1]=f;
        int x=id[j];id[j]=id[j+1];id[j+1]=x;
        x=av[j];av[j]=av[j+1];av[j+1]=x;
        x=sold[j];sold[j]=sold[j+1];sold[j+1]=x;
        char s[30];
        strcpy(s,from[j]);strcpy(from[j],from[j+1]);strcpy(from[j+1],s);
        strcpy(s,to[j]);strcpy(to[j],to[j+1]);strcpy(to[j+1],s);
        strcpy(s,time[j]);strcpy(time[j],time[j+1]);strcpy(time[j+1],s);
    }
    show();
}

void book(){
    int x,n;
    if(bc==B){printf("Booking limit reached!\n");return;}
    printf("Route ID: ");scanf("%d",&x);
    int i=find(x);
    if(i==-1){printf("Invalid ID!\n");return;}
    printf("Seats: ");scanf("%d",&n);
    if(n<=0||n>av[i]){printf("Invalid seat count!\n");return;}

    bid[bc]=5001+bc;rid[bc]=x;seat[bc]=n;
    printf("Name: ");scanf("%39s",name[bc]);
    printf("Phone: ");scanf("%19s",phone[bc]);
    cost[bc]=n*fare[i];active[bc]=1;
    av[i]-=n;sold[i]+=n;

    printf("\nBooking ID: %d\nPassenger: %s\n",bid[bc],name[bc]);
    printf("Route: %s -> %s (%s)\n",from[i],to[i],time[i]);
    printf("Seats: %d | Fare: %.2f BDT\n",n,cost[bc]);
    bc++;
}

void cancel(){
    int x;
    printf("Booking ID: ");scanf("%d",&x);
    for(int j=0;j<bc;j++)if(bid[j]==x){
        if(!active[j]){printf("Already cancelled!\n");return;}
        int i=find(rid[j]);
        if(i!=-1){av[i]+=seat[j];sold[i]-=seat[j];}
        active[j]=0;
        printf("Ticket cancelled! Seats restored.\n");
        return;
    }
    printf("Booking not found!\n");
}

void records(){
    printf("\nID    Route   Name       Phone       Seats   Amount   Status\n");
    for(int i=0;i<bc;i++)
        printf("%d  %d  %-10s %-12s %d  %.0f  %s\n",
        bid[i],rid[i],name[i],phone[i],seat[i],cost[i],
        active[i]?"Active":"Cancelled");
}

void report(){
    int total=0,top=-1;
    float income=0;
    printf("\nROUTE-WISE SALES REPORT\n");
    for(int i=0;i<rc;i++){
        float rev=sold[i]*fare[i];
        printf("%d %s -> %s | Sold:%d | Revenue:%.0f BDT\n",
        id[i],from[i],to[i],sold[i],rev);
        total+=sold[i];income+=rev;
        if(top==-1||sold[i]>sold[top])top=i;
    }
    printf("Total Tickets: %d\nRevenue: %.0f BDT\n",total,income);
    if(total>0)
        printf("Popular Route: %s -> %s\n",from[top],to[top]);
}

int main(){
    int c;
    do{
        printf("\nINTERCITY BUS RESERVATION\n");
        printf("1. View Routes\n2. Add Route\n3. Search Route\n");
        printf("4. Sort Fare\n5. Book Ticket\n6. Cancel Ticket\n");
        printf("7. Passenger Records\n8. Sales Report\n0. Exit\n");
        printf("Choice: ");scanf("%d",&c);

        switch(c){
            case 1:show();break;
            case 2:add();break;
            case 3:search();break;
            case 4:sort();break;
            case 5:book();break;
            case 6:cancel();break;
            case 7:records();break;
            case 8:report();break;
            case 0:printf("Goodbye!\n");break;
            default:printf("Invalid choice!\n");
        }
    }while(c!=0);
    return 0;
}
