#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "LichSu.h"   
#include "SanPham.h"  

NodeLichSu* taoNodeLichSu(LichSu lsMoi) {
    NodeLichSu* newNode = (NodeLichSu*)malloc(sizeof(NodeLichSu));
    if (newNode == NULL) {
        printf("[-] Loi: Khong the cap phat bo nho cho lich su moi!\n");
        return NULL;
    }
    newNode->data = lsMoi;
    newNode->next = NULL;
    return newNode;
}

void themVaoCuoiLS(NodeLichSu** head, LichSu lsMoi) {
    NodeLichSu* newNode = taoNodeLichSu(lsMoi);
    if (newNode == NULL) return;

    if (*head == NULL) {
        *head = newNode;
        return;
    }
    NodeLichSu* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void giaiPhongLS(NodeLichSu** head) {
    NodeLichSu* current = *head;
    NodeLichSu* nextNode = NULL;
    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
    *head = NULL;
    printf("[+] Da giai phong toan bo bo nho Lich Su tren RAM.\n");
}

void docFileLichSu(NodeLichSu** head, const char* tenFile) {
    FILE* f = fopen(tenFile, "r");
    if (f == NULL) {
        printf("[-] File lich su chua ton tai. Khoi tao lich su trong.\n");
        return;
    }
    LichSu lsTam;
    // Ð?c d? li?u phân tách b?i d?u '|', k?t thúc d?ng b?ng ngày giao d?ch
    while (fscanf(f, "%[^|]|%[^|]|%d|%lf|%[^\n]\n",
                  lsTam.maSP, lsTam.loaiGiaoDich, &lsTam.soLuong,
                  &lsTam.donGiaGD, lsTam.ngayGiaoDich) == 5) {
        themVaoCuoiLS(head, lsTam);
    }
    fclose(f);
    printf("[+] Da tai du lieu lich su tu file len RAM.\n");
}

void ghiFileLichSu(NodeLichSu* head, const char* tenFile) {
    FILE* f = fopen(tenFile, "w");
    if (f == NULL) {
        printf("[-] Loi mo file de ghi lich su!\n");
        return;
    }
    NodeLichSu* temp = head;
    while (temp != NULL) {
        fprintf(f, "%s|%s|%d|%.0f|%s\n",
                temp->data.maSP, temp->data.loaiGiaoDich,
                temp->data.soLuong, temp->data.donGiaGD,
                temp->data.ngayGiaoDich);
        temp = temp->next;
    }
    fclose(f);
    printf("[+] Da luu lich su giao dich xuong file.\n");
}

void inDanhSachLichSu(NodeLichSu* head) {
    if (head == NULL) {
        printf("\n[Thong bao]: Lich su giao dich hien tai dang trong rong!\n");
        return;
    }
    
    printf("\n===================== TOAN BO LICH SU GIAO DICH NHAP XUAT =====================\n");
    printf("%-10s | %-10s | %-10s | %-12s | %-15s | %-15s\n",
           "MA SP", "LOAI GD", "SO LUONG", "DON GIA GD", "THANH TIEN", "NGAY GD");
    printf("---------------------------------------------------------------------------------------------\n");
    
    NodeLichSu* temp = head;
    while (temp != NULL) {
        double thanhTien = temp->data.soLuong * temp->data.donGiaGD;
        printf("%-10s | %-10s | %-10d | %-12.0f | %-15.0f | %-15s\n",
               temp->data.maSP, temp->data.loaiGiaoDich, temp->data.soLuong,
               temp->data.donGiaGD, thanhTien, temp->data.ngayGiaoDich);
        temp = temp->next;
    }
    printf("---------------------------------------------------------------------------------------------\n");
}

void inNhatKyTheoThang(NodeLichSu* head) {
    if (head == NULL) {
        printf("\n[-] Lich su trong! Khong co du lieu de bao cao loc.\n");
        return;
    }

    char chuoiLoc[15];
    printf("\n--- BAO CAO NHAT KY TRONG KY ---\n");
    printf("Nhap ky can loc (Dinh dang MM/YYYY, vi du '06/2026'): ");
    scanf("%s", chuoiLoc);

    printf("\n===================== NHAT KY GIAO DICH TRONG KY (%s) =====================\n", chuoiLoc);
    printf("%-10s | %-10s | %-10s | %-12s | %-15s | %-15s\n",
           "MA SP", "LOAI GD", "SO LUONG", "DON GIA GD", "THANH TIEN", "NGAY GD");
    printf("---------------------------------------------------------------------------------------------\n");

    NodeLichSu* temp = head;
    int timThay = 0;
    while (temp != NULL) {
        // Thu?t toán ki?m tra chu?i con th? công: N?u chu?i ngày "20/06/2026" ch?a c?m "06/2026"
        if (strstr(temp->data.ngayGiaoDich, chuoiLoc) != NULL) {
            double thanhTien = temp->data.soLuong * temp->data.donGiaGD;
            printf("%-10s | %-10s | %-10d | %-12.0f | %-15.0f | %-15s\n",
                   temp->data.maSP, temp->data.loaiGiaoDich, temp->data.soLuong,
                   temp->data.donGiaGD, thanhTien, temp->data.ngayGiaoDich);
            timThay++;
        }
        temp = temp->next;
    }

    if (timThay == 0) {
        printf("[Thong bao] Khong co giao dich nao phat sinh trong ky %s.\n", chuoiLoc);
    }
    printf("---------------------------------------------------------------------------------------------\n");
}
