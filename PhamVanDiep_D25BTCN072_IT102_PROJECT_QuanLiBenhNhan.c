#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#define MAX 100 
#define PAGE_SIZE 5 

typedef struct{
	char cardId[10];
	char name[50]; 
	char phone[15]; 
	double debt; 
	int visitDays; 
}Patient;

typedef struct{
	char recId[20]; 
	char cardId[10];
	char date[20]; 
	char status[20]; 
}Record;

int isStringValid(char str[]);
int isValidName(char name[]);
int isValidCCCD(char cccd[]);
int isValidPhone(char phone[]); 
int findPatientIndexById(Patient *patients, int length, const char *cardId);
int isDateExist(Record *records, int recordLength, const char *cardId, const char *date);
void generateRecId(char *recId, int recordLength);
int isValidDate(char date[]);
int hasPatientBeenDischargedByRecord(Record *records, int recordLength, const char *cardId);
void deletePatient(Patient *patients, int *length, int index);
void sortPatientsByDebt(Patient patients[], int length, int sortOrder);
void printMenu();
int isNoInput(char str[]);

void createNewPatient(Patient *patients, int *length);
void updatePatientInfo(Patient *patients, int length, Record *records, int recordLength);
void dischargePatient(Patient *patients, int *length);
void showCurrentPatients(Patient *patients, int length);
void searchPatient(Patient *patients, int length);
void sortByDebt(Patient patients[], int length);
void createRecord(Patient *patients, int patientLength, Record *records, int *recordLength);
void viewMedicalHistory(Patient *patients, int patientLength, Record *records, int recordLength);

int main(void){
	int choice=0;
    int patientLength=0; 
	Patient patients[MAX];
    int recordLength = 0;
    Record records[MAX];
    
	char input[MAX];

    Patient samplePatients[] = {
        {"111111111", "Nguyen Van A", "0901111111", 50000.0, 2},
        {"222222222", "Tran Thi B", "0902222222", 150000.0, 1},
        {"333333333", "Le Van C", "0903333333", 0.0, 5},
        {"444444444", "Pham Thi D", "0904444444", 20000.0, 3},
        {"555555555", "Hoang Van E", "0905555555", 90000.0, 1},
        {"666666666", "Vu Thi F", "0906666666", 300000.0, 4},
        {"777777777", "Dinh Van G", "0907777777", 75000.0, 2},
        {"888888888", "Bui Thi H", "0908888888", 10000.0, 1},
        {"999999999", "Do Van I", "0909999999", 250000.0, 6},
        {"000000000", "Cao Thi K", "0900000000", 120000.0, 3}
    };

    int numSamplePatients = 10;
    for (int i = 0; i < numSamplePatients; i++) {
        patients[patientLength++] = samplePatients[i];
    }
    
	do{
		printMenu();
		int valid_choice = 0;
		do {
		    printf("Nhap vao lua chon cua ban tu 1->9: ");
		    
		    if (fgets(input, sizeof(input), stdin) == NULL) {
		        valid_choice = 0;
		        continue;
		    }
		    input[strcspn(input, "\n")] = 0;
		    if (input[0] == ' ' || input[0] == '\0') {
		        printf("Loi nhap lieu! Khong duoc de trong hoac co khoang trang o dau. Vui long nhap lai.\n");
		        valid_choice = 0;
		        continue;
		    }
		    
		    if (sscanf(input, "%d", &choice) != 1) {
		        printf("Loi nhap lieu! Lua chon phai la mot so nguyen. Vui long nhap lai.\n");
		        valid_choice = 0;
		    } else if (choice < 1 || choice > 9) {
		        printf("Vui long chon lai chuc nang tu 1 den 9!\n");
		        valid_choice = 0;
		    } else {
		        valid_choice = 1;
		    }
		} while (valid_choice == 0); 																							
		
		switch(choice){
			case 1:{																								
				createNewPatient(patients,&patientLength);
				break;
			}
			case 2:{
				updatePatientInfo(patients, patientLength, records, recordLength);
				break;
			}
			case 3:{
				dischargePatient(patients,&patientLength);
				break;
			}
			case 4:{
				showCurrentPatients(patients,patientLength);
				break;
			}
			case 5:{
				searchPatient(patients,patientLength);
				break;
			}
			case 6:{
				sortByDebt(patients,patientLength);
				break;
			}
			case 7:{
				createRecord(patients, patientLength, records, &recordLength);
				break;
			}
			case 8:{
				viewMedicalHistory(patients, patientLength, records, recordLength);
				break;                 
			}
			case 9:{
				printf("TAM BIET!!!");
				break;
			}
			default:{
				printf("Vui long chon lai chuc nang 1->9!");
				break;
			}
		}
	}while(choice!=9);
    return 0; 
}

// Kiểm tra chuỗi không rỗng
int isStringValid(char str[]) {
    if (str[0] == '\0'){
        return 0;
    }
    if (str[0] == ' '){
        return 0;
    }
    return 1;
}

// Kiểm tra tên chỉ chứa chữ
int isValidName(char name[]) {
    int length = strlen(name);
    for (int i = 0; i < length; i++) {
        if (!isalpha(name[i]) && name[i] != ' ') {
            return 0;
        }
    }
    return 1;
}

// Kiểm tra CCCD
int isValidCCCD(char cccd[]){
	int length = strlen(cccd);
	
	if(length!=9){
		return 0;
	}
	
	for(int i=0; i < length; i++){
		if(!isdigit(cccd[i])){
			return 0;
		}
	}
	return 1;
}

// Kiểm tra số điện thoại
int isValidPhone(char phone[]){
    int length = strlen(phone);
    
    if(length != 10){
    	return 0;
	}
	
	if(phone[0] != '0'){
		return 0;
	}
	
	for(int i=0; i < length; i++){
		if(!isdigit(phone[i])){
			return 0;
		}
	}
	return 1;
}

// Linear Search
int findPatientIndexById(Patient *patients, int length, const char *cardId) {
    for (int i = 0; i < length; i++) {
        if (strcmp(patients[i].cardId, cardId) == 0) {
            return i;
        }
    }
    return -1;
}

// Kiểm tra trùng ngày khám
int isDateExist(Record *records, int recordLength, const char *cardId, const char *date) {
    for (int i = 0; i < recordLength; i++) {
        if (strcmp(records[i].cardId, cardId) == 0 && strcmp(records[i].date, date) == 0) {
            return 1;
        }
    }
    return 0;
}

// Sinh mã record
void generateRecId(char *recId, int recordLength) {
    sprintf(recId, "R%03d", recordLength + 1); 
}

// Kiểm tra ngày hợp lệ
int isValidDate(char date[]) {
    int day, month, year;
    int length = strlen(date);

    if (length != 10 || date[2] != '/' || date[5] != '/') return 0;
    for (int i = 0; i < length; i++) {
        if (i != 2 && i != 5) { 
            if (!isdigit(date[i])) return 0;
        }
    }
    
    if (sscanf(date, "%d/%d/%d", &day, &month, &year) != 3) {
        return 0;
    }
    
    if (year < 1900 || month < 1 || month > 12) { 
        return 0;
    }
    
    int isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    
    if (day < 1) {
        return 0;
    }

    if (month == 2) {
        if (isLeap) {
            if (day > 29) return 0;
        } else {
            if (day > 28) return 0;
        }
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        if (day > 30) return 0;
    } else {
        if (day > 31) return 0;
    }

    return 1;
}

int isNoInput(char str[]) {
    char lower_str[50];
    strncpy(lower_str, str, 49);
    lower_str[49] = '\0';
    for (int i = 0; lower_str[i]; i++) {
        lower_str[i] = tolower(lower_str[i]);
    }
    
    if (strcmp(lower_str, "no") == 0) {
        return 1;
    }
    return 0;
}

// Kiểm tra xuất viện
int hasPatientBeenDischargedByRecord(Record *records, int recordLength, const char *cardId) {
    for (int i = 0; i < recordLength; i++) {
        if (strcmp(records[i].cardId, cardId) == 0 && strcmp(records[i].status, "Xuat vien") == 0) {
            return 1;
        }
    }
    return 0;
}

// Dịch trái mảng
void deletePatient(Patient *patients, int *length, int index) {
    if (index < 0 || index >= *length) {
        return;
    }
    
    for (int i = index; i < *length - 1; i++) {
        patients[i] = patients[i + 1];
    }
    (*length)--;
}

// Bubble Sort
void sortPatientsByDebt(Patient patients[], int length, int sortOrder) {
    for (int i = 0; i < length - 1; i++) {
        for (int j = 0; j < length - i - 1; j++) {
            int swap_needed = 0;

            if (sortOrder == 1 && patients[j].debt > patients[j+1].debt) {
                swap_needed = 1;
            } 
            else if (sortOrder == 2 && patients[j].debt < patients[j+1].debt) {
                swap_needed = 1;
            }

            if (swap_needed) {
                Patient temp = patients[j];
                patients[j] = patients[j+1];
                patients[j+1] = temp;
            }
        }
    }
}

void printMenu(){
	printf("\n====================MENU======================\n");
	printf("|%-44s|\n","1.Tiep nhan benh nhan moi");
	printf("|%-44s|\n","2.Cap nhap thong tin benh nhan");
	printf("|%-44s|\n","3.Xuat vien");
	printf("|%-44s|\n","4.Hien thi danh sach benh nhan");
	printf("|%-44s|\n","5.Tim kiem benh nhan");
	printf("|%-44s|\n","6.Sap xep danh sach benh nhan");
	printf("|%-44s|\n","7.Ghi nhan kham benh");
	printf("|%-44s|\n","8.Xem lich su kham benh");
	printf("|%-44s|\n","9.Thoat");
	printf("==============================================\n");
}

// Thêm bệnh nhân
void createNewPatient(Patient *patients, int *length) {
    if (*length >= MAX) {
        printf("\nDanh sach benh nhan da day! Khong the tiep nhan them.\n");
        return;
    }

    Patient patient;
    char input[MAX];
    int pos;

    printf("\n------ Nhap thong tin benh nhan moi (STT: %d) ------\n", *length + 1);

    do {
        pos = 0;
        printf("Nhap vao CCCD (9 chu so): ");
        fgets(patient.cardId, sizeof(patient.cardId), stdin);
        patient.cardId[strcspn(patient.cardId, "\n")] = 0;
        fflush(stdin);

        if (!isStringValid(patient.cardId)) {
            printf("Ma benh nhan khong duoc de trong! Vui long nhap lai.\n");
            pos = 1;
            continue;
        }
        if (!isValidCCCD(patient.cardId)) {
            printf("CCCD khong hop le! Phai co DUNG 9 chu so. Vui long nhap lai.\n");
            pos = 1;
            continue;
        }
        for (int j = 0; j < *length; j++) {
            if (strcmp(patients[j].cardId, patient.cardId) == 0) {
                printf("Ma CCCD nay da ton tai trong he thong! Vui long nhap lai.\n");
                pos = 1;
                break;
            }
        }
    } while (pos);

    do {
        pos = 0;
        printf("Nhap vao ten benh nhan (chi nhap chu): ");
        fgets(patient.name, sizeof(patient.name), stdin);
        patient.name[strcspn(patient.name, "\n")] = 0;

        if (!isStringValid(patient.name)) {
            printf("Ten khong duoc de trong! Vui long nhap lai.\n");
            pos = 1;
            continue;
        }
        if (!isValidName(patient.name)) {
            printf("Ten khong duoc chua so hoac ky tu dac biet! Vui long nhap lai.\n");
            pos = 1;
        }
    } while (pos);

    do {
        pos = 0;
        printf("Nhap vao SDT (10 chu so): ");
        fgets(patient.phone, sizeof(patient.phone), stdin);
        patient.phone[strcspn(patient.phone, "\n")] = 0;

        if (!isStringValid(patient.phone)) {
            printf("SDT khong duoc de trong! Vui long nhap lai.\n");
            pos = 1;
        } else if (!isValidPhone(patient.phone)) {
            printf("SDT khong hop le! Phai co 10 chu so, bat dau bang so 0.\n");
            pos = 1;
        }
    } while (pos);

    do {
        pos = 0;
        printf("Nhap vao cong no hien tai: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            pos = 1;
            continue;
        }
        input[strcspn(input, "\n")] = 0;

        double temp_debt;
        if (sscanf(input, "%lf", &temp_debt) != 1) {
            printf("Loi! Cong no phai la mot con so. Vui long nhap lai.\n");
            pos = 1;
        } else if (temp_debt <= 0) {
            printf("Cong no khong duoc am va khong duoc bang 0. Vui long nhap lai.\n");
            pos = 1;
        } else {
            patient.debt = temp_debt;
        }
    } while (pos);

    patient.visitDays = 0;
    patients[*length] = patient;
    (*length)++;

    printf("\nTiep nhan benh nhan thanh cong!\n");
}

// Cập nhật thông tin
void updatePatientInfo(Patient *patients, int length, Record *records, int recordLength){
    if (length == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Vui long them benh nhan truoc (Chuc nang 1).\n");
        return; 
    }
    
	char id[10], input[MAX];
	int pos;
	int patientIndex = -1;

	do {
	    pos = 0;
	    printf("Nhap vao CCCD benh nhan muon cap nhap: ");
	    if(fgets(id, sizeof(id), stdin) == NULL){
	        pos = 1;
	        continue;
	    }
	    id[strcspn(id, "\n")] = 0;
	    fflush(stdin);
	    
	    if (!isStringValid(id)) {
	        printf("CCCD khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
	        pos = 1;
	        continue; 
	    }
	    
	    patientIndex = findPatientIndexById(patients, length, id);
	    if (patientIndex == -1) {
	        printf("Khong tim thay ma CCCD nay trong danh sach.\n");
	        return;
	    }
	} while (pos);
	
	int i = patientIndex;

    if (hasPatientBeenDischargedByRecord(records, recordLength, id)) {
        printf("\nKHONG THE CAP NHAT! Benh nhan da duoc ghi nhan 'XUAT VIEN' qua chuc nang F07.\n");
        return; 
    }
    
    printf("\n(Nhap 'no' neu khong muon cap nhat)\n");

    char new_name[50];
	do{
		pos = 0;
		printf("Nhap vao ten moi cua benh nhan (Hien tai: %s): ", patients[i].name);
		fgets(new_name, sizeof(new_name), stdin);
		new_name[strcspn(new_name,"\n")]=0;
		
		if (isNoInput(new_name)) {
		    printf("Bo qua cap nhat Ten.\n");
		    break;
		}

		if (!isStringValid(new_name)) {
			printf("Ten benh nhan khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
			pos = 1;
			continue;
		} 
		if (!isValidName(new_name)) {
			printf("Ten benh nhan khong duoc chua so hoac ky tu dac biet! Vui long nhap lai.\n");
			pos = 1;
		}
	}while (pos);
	
	if (!isNoInput(new_name)) { 
	    strcpy(patients[i].name, new_name);
	}

	char new_phone[15];
	do{
		pos = 0;
		printf("Nhap vao SDT moi cua benh nhan (Hien tai: %s): ", patients[i].phone);
		fgets(new_phone, sizeof(new_phone), stdin);
		new_phone[strcspn(new_phone,"\n")]=0;
		
		if (isNoInput(new_phone)) { 
		    printf("Bo qua cap nhat SDT.\n");
		    break; 
		}
		
		if (!isStringValid(new_phone)) {
		    printf("SDT khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
		    pos = 1;
		    continue;
		} 
		else if(strlen(new_phone) != 10 || !isValidPhone(new_phone)){
			printf("SDT khong hop le! Phai co DUNG 10 chu so va toan so\n");
			pos = 1;
		}
	}while(pos);
	
	if (!isNoInput(new_phone)) { 
	    strcpy(patients[i].phone, new_phone);
	}
	
	char new_debt_str[MAX];
	do{
		pos = 0;
		printf("Nhap vao cong no moi (Hien tai: %.1lf): ", patients[i].debt);
		if(fgets(new_debt_str, sizeof(new_debt_str), stdin) == NULL){
			pos = 1; 
			continue;
		}
		new_debt_str[strcspn(new_debt_str, "\n")] = 0;
		
		if (isNoInput(new_debt_str)) {
		    printf("Bo qua cap nhat Cong no.\n");
		    break;
		}
		
		if (!isStringValid(new_debt_str)) {
			printf("Khong duoc de trong hoac co khoang trang o dau! Vui long nhap lai.\n");
			pos = 1;
			continue;
		}
		
		double new_debt;
		if(sscanf(new_debt_str, "%lf", &new_debt) != 1){ 
			printf("Loi nhap lieu! Cong no phai la so. Vui long nhap lai.\n");
			pos = 1;
		} else if(new_debt < 0){
			printf("Cong no khong duoc am! Vui long nhap lai.\n");
			pos = 1;
		}else{
		    patients[i].debt = new_debt; 
			pos = 0;
		}
	}while(pos);
			
	printf("CAP NHAP THANH CONG!\n");
}

// Xuất viện
void dischargePatient(Patient *patients, int *length){
    if (*length == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Vui long them benh nhan truoc (Chuc nang 1).\n");
        return; 
    }
    
    char id[10];
    int pos;
    int patientIndex = -1;

    do {
        pos = 0;
        printf("Nhap CCCD benh nhan can xuat vien: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = 0;
        fflush(stdin);

        if (!isStringValid(id)) {
            printf("CCCD khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
            pos = 1;
            continue;
        }
        
        patientIndex = findPatientIndexById(patients, *length, id);
        if (patientIndex == -1) {
            printf("Khong tim thay benh nhan voi CCCD da nhap!\n");
            return;
        }

    } while (pos);
    
    int i = patientIndex;

    if (patients[i].debt > 0) {
        printf("Benh nhan con no %.1lf. KHONG CHO PHEP XUAT VIEN VI CONG NO LON HON 0.\n", patients[i].debt);
        printf("Vui long yeu cau benh nhan thanh toan cong no truoc khi xuat vien.\n");
        return;
    }
    deletePatient(patients, length, i);
    printf("Da xuat vien thanh cong!\n");
}

// Hiển thị danh sách
void showCurrentPatients(Patient *patients, int length) {
    if (length == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Vui long them benh nhan truoc (Chuc nang 1).\n");
        return;
    }
    
    int activeLength = length;

    int totalPages = (activeLength + PAGE_SIZE - 1) / PAGE_SIZE;
    int currentPage = 1;
    int choice;
    char input[MAX];

    do {
        int start_index = (currentPage - 1) * PAGE_SIZE;	
        int end_index = start_index + PAGE_SIZE;
        if (end_index > activeLength) {
            end_index = activeLength;
        }

        printf("\n========================================================================================\n");
        printf("| %-9s | %-20s | %-12s | %-10s | %-12s |\n", 
               "CCCD", "TEN BENH NHAN", "SDT", "CONG NO", "SO NGAY KHAM");
        printf("========================================================================================\n");
        for (int i = start_index; i < end_index; i++) {
            printf("| %-9s | %-20s | %-12s | %-10.1lf | %-12d |\n",
                   patients[i].cardId, 
                   patients[i].name, 
                   patients[i].phone, 
                   patients[i].debt, 
                   patients[i].visitDays);
        }
        printf("========================================================================================\n");							

        printf("Trang %d/%d. (Tong so benh nhan: %d)\n", currentPage, totalPages, activeLength);
        printf("--- Chon trang muon hien thi ---\n");
        for(int i = 1; i <= totalPages; i++){
            if (i == currentPage) {
                printf("  %d: Chon trang %d (Trang hien tai)\n", i, i);
            } else {
                printf("  %d: Chon trang %d\n", i, i);
            }
        }
        printf("  0: Thoat che do xem\n");
        
        int pos;
        do {
            pos = 0;
            printf("Nhap lua chon cua ban (1-%d hoac 0): ", totalPages);
            if (fgets(input, sizeof(input), stdin) == NULL) {
                pos = 1;
                continue;
            }
            input[strcspn(input, "\n")] = 0;
            
            if (sscanf(input, "%d", &choice) != 1) {
                printf("Loi nhap lieu! Vui long nhap so nguyen.\n");
                pos = 1;
            } 
            else if (choice < 0 || choice > totalPages) {
                printf("Lua chon khong hop le. Vui long chon tu 0 den %d.\n", totalPages);
                pos = 1;
            } else {
                pos = 0;
            }
        } while (pos);

        if (choice == 0) {
            break;
        } else {
            currentPage = choice; 
        }

    } while (1);
    
    printf("\nDa thoat che do xem danh sach benh nhan.\n");
}

// Tìm kiếm theo tên
void searchPatient(Patient *patients, int length) {
    if (length == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Vui long them benh nhan truoc (Chuc nang 1).\n");
        return;
    }

    char search_term[50];
    int pos;
    do {
        pos = 0;
        printf("\nNhap ten (hoac mot phan ten) benh nhan muon tim kiem (phan biet chu hoa/chu thuong): ");
        if (fgets(search_term, sizeof(search_term), stdin) == NULL) {
            pos = 1; 
            continue;
        }
        search_term[strcspn(search_term, "\n")] = 0;
        
        if (!isStringValid(search_term)) { 
            printf("Chuoi tim kiem khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
            pos = 1;
        }
    } while (pos);

    int found_count = 0; 
    Patient found_patients[MAX];

    for (int i = 0; i < length; i++) {
        if (strstr(patients[i].name, search_term) != NULL) {
            found_patients[found_count++] = patients[i];
        }
    }
    
    if (found_count > 0) {
        printf("\n--- TIM THAY %d BENH NHAN PHU HOP ---\n", found_count);
        printf("========================================================================================\n");
        printf("| %-9s | %-20s | %-12s | %-10s | %-12s |\n", 
               "CCCD", "TEN BENH NHAN", "SDT", "CONG NO", "SO NGAY KHAM");
        printf("========================================================================================\n");
        
        for (int i = 0; i < found_count; i++) {
            printf("| %-9s | %-20s | %-12s | %-10.1lf | %-12d |\n",
                   found_patients[i].cardId, 
                   found_patients[i].name, 
                   found_patients[i].phone, 
                   found_patients[i].debt, 
                   found_patients[i].visitDays);
        }
        printf("========================================================================================\n");
        
    } else {
        printf("\nKhong tim thay benh nhan nao co ten chua '%s'.\n", search_term);
    }
}

// Chọn kiểu sắp xếp
void sortByDebt(Patient patients[], int length) {
    if (length == 0) {
        printf("Danh sach benh nhan hien dang trong. Khong the sap xep.\n");
        return;
    }

    int sortOrder;
    char input[10];
    int valid_choice = 0;

    do {
        printf("\n--- SAP XEP DANH SACH BENH NHAN THEO CONG NO ---\n");
        printf("Chon loai sap xep:\n");
        printf("1. Sap tang dan (Thap nhat -> Cao nhat).\n");
        printf("2. Sap giam dan (Cao nhat -> Thap nhat).\n");
        printf("Nhap lua chon cua ban (1 hoac 2): ");
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            continue;
        }
        int len = strcspn(input, "\n");
        input[len] = 0;
        
        if (sscanf(input, "%d", &sortOrder) == 1 && (sortOrder == 1 || sortOrder == 2) && len > 0) {
            valid_choice = 1;
        }
        else {
            printf("Loi nhap lieu! Vui long nhap dung so 1 hoac 2.\n");
            valid_choice = 0;
        }

    } while (valid_choice == 0);

    sortPatientsByDebt(patients, length, sortOrder);
    printf("\nDanh sach benh nhan da duoc sap xep thanh cong!\n");
}

// Ghi nhận khám
void createRecord(Patient *patients, int patientLength, Record *records, int *recordLength){
    
    if (patientLength == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Vui long tiep nhan benh nhan truoc (Chuc nang 1) truoc khi ghi nhan lich kham.\n");
        return; 
    }
    
	char cardId[10];
	char date[20];
	int statusChoice;
	char input[MAX];
	int pos;
	int patientIndex = -1;

	do {
	    pos = 0;
	    printf("Nhap vao CCCD benh nhan can ghi nhan (Phai la 9 chu so va toan so): ");
	    if(fgets(cardId, sizeof(cardId), stdin) == NULL){
	        pos = 1;
	        continue;
	    }
	    cardId[strcspn(cardId, "\n")] = 0;
	    fflush(stdin);
	    
	    if (!isStringValid(cardId)) {
	        printf("Ma benh nhan khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
	        pos = 1;
	        continue; 
	    }
	    
		if(!isValidCCCD(cardId)){ 
			printf("CCCD khong hop le! Phai co DUNG 9 chu so va toan so. Vui long nhap lai.\n");
			pos = 1;
			continue;
		}

	    patientIndex = findPatientIndexById(patients, patientLength, cardId);
	    if (patientIndex == -1) {
	        printf("Khong tim thay benh nhan co ma [%s]\n", cardId); 
	        pos = 1;
	        continue;
	    }
	} while (pos);
	
	if (*recordLength >= MAX) {
	    printf("Danh sach Record da day! Khong the them Record moi.\n");
	    return;
	}

	do {
	    pos = 0;
	    printf("Nhap vao ngay kham (dd/mm/YYYY): ");
	    if(fgets(date, sizeof(date), stdin) == NULL){
	        pos = 1;
	        continue;
	    }
	    date[strcspn(date, "\n")] = 0;
	    
	    if (!isStringValid(date) || !isValidDate(date)) { 
	        printf("Ngay kham khong duoc de trong va phai co dinh dang hop le (dd/mm/YYYY) HOAC ngay thang khong hop le! Vui long nhap lai.\n");
	        pos = 1;
	        continue;
	    }
	    
	    if (isDateExist(records, *recordLength, cardId, date)) {
	        printf("Benh nhan [%s] da duoc ghi nhan vao ngay nay roi. Vui long kiem tra lai!\n", cardId);
	        pos = 1;
	        continue;
	    }
	} while (pos);
    
    do {
        pos = 0;
        printf("\nChon trang thai kham benh:\n");
        printf("1. Tai kham\n");
        printf("2. Theo doi\n");
        printf("3. Xuat vien\n");
        printf("Nhap lua chon (1, 2 hoac 3): ");
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            pos = 1; 
            continue;
        }
        input[strcspn(input, "\n")] = 0;
        
        if (sscanf(input, "%d", &statusChoice) != 1) {
            printf("Loi nhap lieu! Vui long nhap so nguyen (1, 2, hoac 3).\n");
            pos = 1;
        } else if (statusChoice < 1 || statusChoice > 3) {
            printf("Lua chon khong hop le. Vui long chon 1, 2, hoac 3.\n");
            pos = 1;
        }
    } while (pos);
	patients[patientIndex].visitDays++; 
	
	Record newRecord;
	generateRecId(newRecord.recId, *recordLength);
	strcpy(newRecord.cardId, cardId);
	strcpy(newRecord.date, date);
	
	switch (statusChoice) {
        case 1:
            strcpy(newRecord.status, "Tai kham");
            break;
        case 2:
            strcpy(newRecord.status, "Theo doi");
            break;
        case 3:
            strcpy(newRecord.status, "Xuat vien");
            break;
        default:
            strcpy(newRecord.status, "Khac");
            break;
    }
	
	records[*recordLength] = newRecord;
	(*recordLength)++;
	
	printf("Ghi nhan lich kham thanh cong\n");
}

// Xem lịch sử khám
void viewMedicalHistory(Patient *patients, int patientLength, Record *records, int recordLength) {
    if (patientLength == 0) {
        printf("\nDanh sach benh nhan hien tai dang trong. Khong the xem lich su kham benh.\n");
        return; 
    }
    
    char cardId[10];
    int pos;
    int patientIndex = -1;

    do {
        pos = 0;
        printf("Nhap vao CCCD benh nhan can xem lich su: ");
        if(fgets(cardId, sizeof(cardId), stdin) == NULL){
            pos = 1;
            continue;
        }
        cardId[strcspn(cardId, "\n")] = 0;
        fflush(stdin);
        
        if (!isStringValid(cardId)) {
            printf("Ma benh nhan khong duoc de trong va khong duoc co khoang trang o dau! Vui long nhap lai.\n");
            pos = 1;
            continue; 
        }
        
        patientIndex = findPatientIndexById(patients, patientLength, cardId);
        if (patientIndex == -1) {
            printf("Ma benh nhan [%s] khong ton tai trong danh sach Patient.\n", cardId);
            pos = 1;
            continue;
        }
    } while (pos);

    printf("\n--- LICH SU KHAM BENH CUA BENH NHAN [%s] - %s ---\n", 
           cardId, patients[patientIndex].name);

    int found_count = 0;
    Record found_records[MAX];
    
    for (int i = 0; i < recordLength; i++) {
        if (strcmp(records[i].cardId, cardId) == 0) {
            found_records[found_count] = records[i];
            found_count++;
        }
    }
    
    if (found_count == 0) {
        printf("Benh nhan [%s] chua co lich su kham benh nao duoc ghi nhan.\n", cardId);
    } else {
        printf("=========================================================\n");
        printf("| %-8s | %-12s | %-15s |\n", "ID Rec", "Ngay kham", "Trang thai");
        printf("=========================================================\n");
        for (int i = 0; i < found_count; i++) {
            printf("| %-8s | %-12s | %-15s |\n",
                   found_records[i].recId, 
                   found_records[i].date, 
                   found_records[i].status); 
        }
        
        printf("=========================================================\n");
        printf("Tong cong: %d lan kham da duoc ghi nhan.\n", found_count);
    }
}