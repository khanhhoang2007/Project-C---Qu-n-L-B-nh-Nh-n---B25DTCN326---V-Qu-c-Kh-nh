// Project C Quan li benh nhan.
// B25DTCN326 - VuQuocKhanh.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#define MAX 100

typedef struct Patient{
    char cardId[10];
    char name[50];
    char phone[15];
    double debt;
    int visitDays;
} Patient;
typedef struct Record{
    char recId[20];
    char cardId[10];
    char status[20];
} Record;
//
Patient list[MAX];
Record history[MAX];
int pCount = 0;
int rCount = 0;
//
void printMenu();
void intPatients();
void addPatient();
void updatePatient();
void delPatient();
void printPatient();
void searchPatient();
void sortPatient();
int isValidDate(const char *d);
void checkPatient(); //hàm này tác động lên cả patient và record.
void historyPatient(Patient patList[], int patCount, Record recList[], int recCount); //hàm này chỉ tác động lên record

int main(){
	intPatients();
    int choice;
    do {
        printMenu();
        while (1) { 
            char input[10];
            printf("Nhap lua chon cua ban: ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = 0;
            if (strlen(input) == 0) {
                printf("Loi: Khong duoc de trong!\n");
                continue;
            }
            if (sscanf(input, "%d", &choice) != 1) {
                printf("Loi: Vui long nhap so hop le!\n");
                continue;
            }
            if (choice < 0 || choice > 8) {
                printf("Loi: Lua chon khong hop le!\n");
                continue;
            }
            break;
        }
        switch(choice){
            case 1:
				addPatient();
				break;
            case 2: 
				updatePatient(); 
				break;
            case 3: 
				delPatient(); 
				break;
            case 4: 	
				printPatient(); 
				break;
            case 5: 
				searchPatient(); 
				break;
            case 6: 
				sortPatient(list, pCount); 
				break;
            case 7: 
				checkPatient(); 
				break;
            case 8: 
				historyPatient(list, pCount, history, rCount); 
				break;
            case 0: 	
				printf("Thoat chuong trinh.\n"); 
				break;
        }
    } while(choice != 0);

    return 0;
}

void printMenu(){
    printf("==============MENU==============\n");
    printf("1.Nhap thong tin benh nhan\n");
    printf("2.Cap nhat thong tin benh nhan\n");
    printf("3.Xuat vien\n");
    printf("4.Hien thi danh sach benh nhan\n");
    printf("5.Tim kiem benh nhan\n");
    printf("6.Sap xep danh sach benh nhan\n");
    printf("7.Ghi nhan benh nhan\n");
    printf("8.Xem lich su kham benh\n");
    printf("0.Thoat chuong trinh\n");
    printf("================================\n");
}
void intPatients() {
    strcpy(list[0].cardId, "1");
    strcpy(list[0].name, "Vu Quoc Khanh");
    strcpy(list[0].phone, "0923456789");
    list[0].debt = 200000;
    list[0].visitDays = 2;

    strcpy(list[1].cardId, "2");
    strcpy(list[1].name, "Ngo Xuan Tai");
    strcpy(list[1].phone, "0987654321");
    list[1].debt = 150000;
    list[1].visitDays = 3;

    strcpy(list[2].cardId, "3");
    strcpy(list[2].name, "Vu Anh Duc");
    strcpy(list[2].phone, "0912233445");
    list[2].debt = 500000;
    list[2].visitDays = 10;

    strcpy(list[3].cardId, "4");
    strcpy(list[3].name, "Cao Xuan Cuong");
    strcpy(list[3].phone, "0933445566");
    list[3].debt = 0;
    list[3].visitDays = 4;

    strcpy(list[4].cardId, "5");
    strcpy(list[4].name, "Khanh Huyen");
    strcpy(list[4].phone, "0977889900");
    list[4].debt = 200000;
    list[4].visitDays = 2;

    strcpy(list[5].cardId, "6");
    strcpy(list[5].name, "Nguyen Tuan Viet");
    strcpy(list[5].phone, "0966998877");
    list[5].debt = 70000;
    list[5].visitDays = 1;
    
    strcpy(list[6].cardId, "7");
    strcpy(list[6].name, "Nguyen Nhu Quynh");
    strcpy(list[6].phone, "0999876542");
    list[6].debt = 120000;
    list[6].visitDays = 3;

    pCount = 7;
}
void addPatient(){
    if (pCount >= MAX) {
        printf("Danh sach da day!\n");
        return;
    }
    Patient a;
    while (1) {
    printf("Nhap ID(toi da 9 ki tu): ");

    char flag[20]; 
    fgets(flag, sizeof(flag), stdin);
    flag[strcspn(flag, "\n")] = 0; 

    if (strlen(flag) == 0) {
        printf("Loi: ID khong duoc de trong!\n");
        continue;
    }

    if (flag[0] == '-') {
        printf("Loi dinh dang!\n");
        continue;
    }

    if (strlen(flag) > 9) {
        printf("Loi: ID chi duoc toi da 9 ky tu!\n");
        continue;
    }
    int duplicate = 0;
    for (int i = 0; i < pCount; i++) {
        if (strcmp(list[i].cardId, flag) == 0) {
            duplicate = 1;
            break;
        }
    }
    if (duplicate) {
        printf("Loi: ID da ton tai, vui long nhap ID khac!\n");
        continue;
}
    strcpy(a.cardId, flag);
    break;
}

    while (1) {
        printf("Nhap ten benh nhan: ");
        fgets(a.name, sizeof(a.name), stdin);
        a.name[strcspn(a.name, "\n")] = 0;

        if (strlen(a.name) == 0) {
            printf("Loi ten khong duoc de trong!\n");
            continue;
        }
        int valid = 1;
        for (size_t i = 0; i < strlen(a.name); i++) {
            if (!(isalpha((unsigned char)a.name[i]) || a.name[i] == ' ')) {
                valid = 0;
                break;
            }
        }
        if (!valid) {
            printf("Loi dinh dang!\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap so dien thoai (10 chu so): ");
        char buffer[20];
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = 0;

        int len = strlen(buffer);
        int valid = 1;
        if (len != 10) {
            printf("Loi so dien thoai phai co 10 chu so!\n");
            continue;
        }
        for (int i = 0; i < len; i++) {
            if (!isdigit((unsigned char)buffer[i])) {
                valid = 0;
                break;
            }
        }
        if (!valid) {
            printf("Loi dinh dang!\n");
            continue;
        }
        strcpy(a.phone, buffer);
        break;
    }

    while (1) {
        printf("Nhap cong no (>= 0): ");
        char buffer[50];
        fgets(buffer, sizeof(buffer), stdin);
        if (buffer[0] == '\n' || buffer[0] == '\0') {
            printf("Loi: Cong no khong duoc de trong!\n");
            continue;
        }
        if (sscanf(buffer, "%lf", &a.debt) != 1) {
            printf("Loi: Vui long nhap so hop le!\n");
            continue;
        }
        if (a.debt < 0) {
            printf("Loi: Cong no phai >= 0!\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap so ngay kham (>= 0): ");
        char buffer[50];
        fgets(buffer, sizeof(buffer), stdin);
        if (buffer[0] == '\n' || buffer[0] == '\0') {
            printf("Loi: So ngay kham khong duoc de trong!\n");
            continue;
        }
        if (sscanf(buffer, "%d", &a.visitDays) != 1) {
            printf("Loi: Vui long nhap so nguyen hop le!\n");
            continue;
        }
        if (a.visitDays < 0) {
            printf("Loi: So ngay kham phai >= 0!\n");
            continue;
        }
        break;
    }

    list[pCount] = a;
    pCount++;
    printf("Da them benh nhan thanh cong!\n");
}

void updatePatient(){
    if(pCount == 0){
        printf("Danh sach benh nhan rong!\n");
        return;
    }
    char id[10];
    printf("Nhap ID benh nhan can cap nhat: ");
    scanf("%9s", id);
    int found = 0;
for(int i = 0; i < pCount; i++){
        if(strcmp(list[i].cardId, id) == 0){
            found = 1;
            getchar();
            printf("Nhap ten moi: ");
            fgets(list[i].name, sizeof(list[i].name), stdin);
            list[i].name[strcspn(list[i].name, "\n")] = 0;
            printf("Nhap so dien thoai moi: ");
            scanf("%14s", list[i].phone);
            printf("Nhap cong no moi: ");
            scanf("%lf", &list[i].debt);
            printf("Nhap so ngay kham moi: ");
            scanf("%d", &list[i].visitDays);
            printf("Cap nhat thong tin thanh cong!\n");
            break;
        }
    }
    if(!found) {
        printf("Khong tim thay benh nhan voi ID nay.\n");
    }
}
void delPatient(){
    if(pCount == 0){
        printf("Danh sach benh nhan rong!\n");
        return;
    }

    char id[10];
    printf("Nhap cardId benh nhan can xuat vien: ");
    scanf("%9s", id);

    int found = -1;

    for(int i = 0; i < pCount; i++){
        if(strcmp(list[i].cardId, id) == 0){
            found = i;
            break;
        }
    }

    if(found == -1){
        printf("Khong tim thay benh nhan voi cardId nay!\n");
        return;
    }
    if(list[found].debt > 0){
        printf("KHONG THE XUAT VIEN: Benh nhan con cong no %.2lf!\n", list[found].debt);
        return;
    }
    for(int i = found; i < pCount - 1; i++){
        list[i] = list[i + 1];
    }
    pCount--;

    printf("Da xoa benh nhan thanh cong!\n");
}
void printPatient(){
    if(pCount == 0){
        printf("Danh sach benh nhan rong!\n");
        return;
    }
    int perPage = 5;  
    int totalPage = (pCount + perPage - 1) / perPage;
    int page = 1;

    while (1){
        int start = (page - 1) * perPage;
        int end = start + perPage;
        if (end > pCount) end = pCount;

        printf("\n=======================DANH SACH BENH NHAN (Trang %d/%d)=======================\n",
               page, totalPage);
        printf("%-10s %-20s %-15s %-10s %-5s\n",
               "ID", "Ten", "SDT", "CongNo", "Ngay");

        for(int i = start; i < end; i++){
            printf("%-10s %-20s %-15s %-10.2lf %-5d\n",
                   list[i].cardId,
                   list[i].name,
                   list[i].phone,
                   list[i].debt,
                   list[i].visitDays);
        }
        printf("=============================================================================\n");

        printf("\n[1] Trang truoc  |  [2] Trang sau  |  [0] Thoat\n");
        printf("Nhap lua chon: ");

        int choice;
        scanf("%d", &choice);
        getchar();

        if (choice == 0) break;
        else if (choice == 1 && page > 1) page--;
        else if (choice == 2 && page < totalPage) page++;
        else printf("Lua chon khong hop le!\n");
    }
}
void searchPatient(){
    if (pCount == 0){
        printf("Danh sach benh nhan rong!\n");
        return;
    }
    char flag[50];  
    while (1) {
        printf("Nhap ten can tim (khong duoc rong): ");

        fgets(flag, sizeof(flag), stdin);
        flag[strcspn(flag, "\n")] = 0; 

        if (strlen(flag) == 0) {
            printf("Loi: Chuoi tim kiem khong duoc de trong!\n");
            continue;
        }
        break;
    }
    int found = 0;
    for (int i = 0; i < pCount; i++) {
        
        char nameLower[50], searchLower[50];

        strcpy(nameLower, list[i].name);
        strcpy(searchLower, flag);

        for (int j = 0; nameLower[j]; j++) nameLower[j] = tolower(nameLower[j]);
        for (int j = 0; searchLower[j]; j++) searchLower[j] = tolower(searchLower[j]);

        if (strstr(nameLower, searchLower) != NULL) {
            found = 1;
            printf("\n=== Tim thay benh nhan ===\n");
            printf("ID: %s\n", list[i].cardId);
            printf("Ten: %s\n", list[i].name);
            printf("SDT: %s\n", list[i].phone);
            printf("Cong no: %.2lf\n", list[i].debt);
            printf("So ngay kham: %d\n", list[i].visitDays);
        }
    }
    if (!found){
        printf("Khong tim thay benh nhan phu hop!\n");
    }
}
void sortPatient(Patient list[], int pCount){
    if (pCount == 0) {
        printf("Danh sach rong, khong the sap xep!\n");
        return;
    }

    for (int i = 0; i < pCount - 1; i++) {
        for (int j = 0; j < pCount - i - 1; j++) {
            if (list[j].debt > list[j+1].debt) {
                Patient temp = list[j];
                list[j] = list[j+1];
                list[j+1] = temp;
            }
        }
    }

    printf("\nSap xep theo cong no tang dan thanh cong!\n");
}
int isValidDate(const char *d) {
    if (strlen(d) != 10) return 0;
    if (d[2] != '/' || d[5] != '/') return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(d[i])) return 0;
    }
    return 1;
}
void checkPatient() {
    if (pCount == 0) {
        printf("Danh sach benh nhan rong!\n");
        return;
    }

    char id[20];
    int day, month, year;
    char date[20];

    while (1) {
        printf("Nhap ma benh nhan: ");
        if (!fgets(id, sizeof(id), stdin)) return;
        id[strcspn(id, "\n")] = 0;
        if (strlen(id) == 0) {
            printf("Ma BN khong duoc de trong!\n");
            continue;
        }
        break;
    }

    int idx = -1;
    for (int i = 0; i < pCount; i++) {
        if (strcmp(list[i].cardId, id) == 0) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        printf("Khong tim thay benh nhan co ma %s\n", id);
        return;
    }

    while (1) {
        printf("Nhap ngay (1-31): ");
        if (scanf("%d", &day) != 1 || day < 1 || day > 31) {
            printf("Ngay khong hop le!\n");
            while(getchar() != '\n');
            continue;
        }

        printf("Nhap thang (1-12): ");
        if (scanf("%d", &month) != 1 || month < 1 || month > 12) {
            printf("Thang khong hop le!\n");
            while(getchar() != '\n');
            continue;
        }

        printf("Nhap nam (>=1900): ");
        if (scanf("%d", &year) != 1 || year < 1900) {
            printf("Nam khong hop le!\n");
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n'); 
        snprintf(date, sizeof(date), "%02d/%02d/%04d", day, month, year);
        break;
    }

    for (int i = 0; i < rCount; i++) {
        if (strcmp(history[i].cardId, id) == 0 &&
            strcmp(history[i].status, date) == 0) {
            printf("Benh nhan %s da duoc ghi nhan vao ngay nay roi.\n", id);
            return;
        }
    }

    list[idx].visitDays++;

    Record newRec;
    snprintf(newRec.recId, sizeof(newRec.recId), "REC%03d", rCount + 1);
    strcpy(newRec.cardId, id);
    strcpy(newRec.status, date);

    history[rCount] = newRec;
    rCount++;

    printf("Ghi nhan lich kham ngay %s cho benh nhan %s thanh cong.\n", date, id);
}
void historyPatient(Patient patList[], int patCount, Record recList[], int recCount) {
    if (patCount == 0) {
        printf("Danh sach benh nhan rong!\n");
        return;
    }

    char id[10];
    printf("Nhap cardId benh nhan de xem lich su kham: ");
    scanf("%9s", id);

    int foundPatient = 0;
    for (int i = 0; i < patCount; i++) {
        if (strcmp(patList[i].cardId, id) == 0) {
            foundPatient = 1;
            break;
        }
    }
    if (!foundPatient) {
        printf("Khong tim thay benh nhan voi cardId nay!\n");
        return;
    }

    int foundRecord = 0;
    printf("\n=== Lich su kham benh cua benh nhan %s ===\n", id);
    printf("%-10s %-20s\n", "Ngay", "Trang Thai");
    for (int i = 0; i < recCount; i++) {
        if (strcmp(recList[i].cardId, id) == 0) {
            foundRecord = 1;
            printf("%-10s %-20s\n", recList[i].status, recList[i].status);
        }
    }
    if (!foundRecord) {
        printf("Chua co lich su kham benh!\n");
    }
}
