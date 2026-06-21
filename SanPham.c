#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "LichSu.h"   
#include "SanPham.h"  

NodeSanPham* taoNodeSanPham(SanPham spMoi) {
    NodeSanPham* newNode = (NodeSanPham*)malloc(sizeof(NodeSanPham));
    if (newNode == NULL) {
        printf("[-] Loi: Khong the cap phat bo nho cho san pham moi!\n");
        return NULL;
    }
    newNode->data = spMoi;
    newNode->next = NULL;
    return newNode;
}

void themVaoCuoiSP(NodeSanPham** head, SanPham spMoi) {
    NodeSanPham* newNode = taoNodeSanPham(spMoi);
    if (newNode == NULL) return;

    if (*head == NULL) {
        *head = newNode;
        return;
    }
    NodeSanPham* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

NodeSanPham* timKiemSanPham(NodeSanPham* head, const char* maSP) {
    NodeSanPham* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->data.maSP, maSP) == 0) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void giaoDienTimKiemSP(NodeSanPham* head) {
    char maTim[10];
    printf("\n--- TIM KIEM SAN PHAM ---\n");
    printf("Nhap ma san pham can tim: ");
    scanf("%s", maTim);
    
    NodeSanPham* kq = timKiemSanPham(head, maTim);
    if (kq == NULL) {
        printf("[-] Khong tim thay san pham co ma %s trong kho!\n", maTim);
    } else {
        printf("[+] THONG TIN SAN PHAM TIM THAY:\n");
        printf(" - Ma SP: %s\n", kq->data.maSP);
        printf(" - Ten SP: %s\n", kq->data.tenSP);
        printf(" - Loai hang: %s\n", kq->data.loaiHang);
        printf(" - Don vi tinh: %s\n", kq->data.donViTinh);
        printf(" - So luong ton: %d\n", kq->data.soLuongTon);
        printf(" - Don gia nhap: %.0f VND\n", kq->data.giaNhap);
        printf(" - Don gia xuat: %.0f VND\n", kq->data.giaXuat);
    }
}

void giaiPhongSP(NodeSanPham** head) {
    NodeSanPham* current = *head;
    NodeSanPham* nextNode = NULL;
    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
    *head = NULL;
    printf("[+] Da giai phong toan bo bo nho San Pham tren RAM.\n");
}


void docFileSanPham(NodeSanPham** head, const char* tenFile) {
    FILE* f = fopen(tenFile, "r");
    if (f == NULL) {
        printf("[-] File san pham chua ton tai. Khoi tao kho trong.\n");
        return;
    }
    SanPham spTam;
    while (fscanf(f, "%[^|]|%[^|]|%[^|]|%[^|]|%d|%d|%lf|%lf\n",
                  spTam.maSP, spTam.tenSP, spTam.loaiHang, spTam.donViTinh,
                  &spTam.soLuongTon, &spTam.nguongToiThieu,
                  &spTam.giaNhap, &spTam.giaXuat) == 8) {
        themVaoCuoiSP(head, spTam);
    }
    fclose(f);
    printf("[+] Da tai du lieu san pham tu file len RAM.\n");
}

void ghiFileSanPham(NodeSanPham* head, const char* tenFile) {
    FILE* f = fopen(tenFile, "w");
    if (f == NULL) {
        printf("[-] Loi mo file de ghi san pham!\n");
        return;
    }
    NodeSanPham* temp = head;
    while (temp != NULL) {
        fprintf(f, "%s|%s|%s|%s|%d|%d|%.0f|%.0f\n",
                temp->data.maSP, temp->data.tenSP, temp->data.loaiHang, temp->data.donViTinh,
                temp->data.soLuongTon, temp->data.nguongToiThieu, 
                temp->data.giaNhap, temp->data.giaXuat);
        temp = temp->next;
    }
    fclose(f);
    printf("[+] Da luu danh sach san pham xuong file.\n");
}


void inDanhSachSP(NodeSanPham* head) {
    printf("\n======================================== DANH SACH SAN PHAM TRONG KHO ========================================\n");
    printf("%-10s | %-18s | %-12s | %-8s | %-8s | %-10s | %-10s | %-10s | %-15s\n",
           "Ma SP", "Ten San Pham", "Loai Hang", "DVT", "SL Ton", "Nguong Toi", "Gia Nhap", "Gia Xuat", "Gia Tri Ton");
    printf("--------------------------------------------------------------------------------------------------------------\n");
    
    NodeSanPham* temp = head;
    double tongToanKho = 0;
    while (temp != NULL) {
        double tongGiaTrivon = temp->data.soLuongTon * temp->data.giaNhap;
        tongToanKho += tongGiaTrivon;
        
        printf("%-10s | %-18s | %-12s | %-8s | %-8d | %-10d | %-10.0f | %-10.0f | %-15.0f%s\n",
               temp->data.maSP, temp->data.tenSP, temp->data.loaiHang, temp->data.donViTinh,
               temp->data.soLuongTon, temp->data.nguongToiThieu, temp->data.giaNhap, temp->data.giaXuat,
               tongGiaTrivon, (temp->data.soLuongTon < temp->data.nguongToiThieu) ? " [!] HET HANG" : "");
        temp = temp->next;
    }
    printf("--------------------------------------------------------------------------------------------------------------\n");
    printf("TONG GIA TRI HANG TON KHO HIEU LUC (THEO GIA VON): %.0f VND\n", tongToanKho);
    printf("==============================================================================================================\n");
}

void inSanPhamSapHetHang(NodeSanPham* head) {
    printf("\n========= CANH BAO: DANH SACH SAN PHAM SAP HET HANG (DUOI NGUONG) =========\n");
    printf("%-10s | %-20s | %-10s | %-12s | %-12s\n", "Ma SP", "Ten San Pham", "DVT", "So Luong Ton", "Ngug Toi Thieu");
    printf("----------------------------------------------------------------------------\n");
    
    NodeSanPham* temp = head;
    int dem = 0;
    while (temp != NULL) {
        if (temp->data.soLuongTon < temp->data.nguongToiThieu) {
            printf("%-10s | %-20s | %-10s | %-12d | %-12d\n", 
                   temp->data.maSP, temp->data.tenSP, temp->data.donViTinh, temp->data.soLuongTon, temp->data.nguongToiThieu);
            dem++;
        }
        temp = temp->next;
    }
    if (dem == 0) {
        printf("[Thong bao] Kho hang an toan! Khong co san pham nao duoi nguong toi thieu.\n");
    }
    printf("----------------------------------------------------------------------------\n");
}

void xulyHoadonSP(NodeSanPham** head, NodeLichSu** danhSachLS, int loaiGiaoDich) {
    if (*head == NULL && loaiGiaoDich == 2) {
        printf("[-] Kho hang trong! Khong co san pham nao de thuc hien xuat kho.\n");
        return;
    }
    
    HoaDon hd;
    hd.danhSachSP = NULL;
    hd.tongTien = 0;
    hd.loaiHD = loaiGiaoDich;

    printf("\n========= TAO HOA DON MOI =========\n");
    printf("Nhap ma hoa don: "); 
    scanf("%s", hd.maHD);
    getchar();
    
    char tiepTuc = 'y';
    while (tiepTuc == 'y' || tiepTuc == 'Y') {
        char maTim[10];
        printf("\nNhap ma san pham muon cho vao hoa don: "); 
        scanf("%s", maTim);
        getchar(); // Xóa b? nh? ð?m
        
        NodeSanPham* spTrongKho = timKiemSanPham(*head, maTim);
        
        if (spTrongKho == NULL) {
            if (hd.loaiHD == 1) { 
                SanPham spMoi;
                strcpy(spMoi.maSP, maTim);
                printf("[+] Day la SP moi! Nhap ten san pham: ");
                fgets(spMoi.tenSP, sizeof(spMoi.tenSP), stdin);
                spMoi.tenSP[strcspn(spMoi.tenSP, "\n")] = '\0';
                
                printf("Nhap loai hang: ");
                fgets(spMoi.loaiHang, sizeof(spMoi.loaiHang), stdin);
                spMoi.loaiHang[strcspn(spMoi.loaiHang, "\n")] = '\0';
                
                printf("Nhap don vi tinh: ");
                scanf("%s", spMoi.donViTinh);
                printf("Nhap nguong toi thieu: ");
                scanf("%d", &spMoi.nguongToiThieu);
                printf("Nhap gia nhap: ");
                scanf("%lf", &spMoi.giaNhap);
                printf("Nhap gia xuat: ");
                scanf("%lf", &spMoi.giaXuat);
                spMoi.soLuongTon = 0; 
                
                themVaoCuoiSP(head, spMoi);
                spTrongKho = timKiemSanPham(*head, maTim); 
            } else {
                printf("[-] San pham khong ton tai trong danh muc kho! Khong the xuat.\n");
                printf("Tiep tuc them san pham vao hoa don nay? (y/n): ");
                scanf(" %c", &tiepTuc);
                continue;
            }
        }
        
        int slYeuCau;
        printf("[+] Tim thay SP: %s (Ton hien tai: %d %s)\n", 
               spTrongKho->data.tenSP, spTrongKho->data.soLuongTon, spTrongKho->data.donViTinh);
        printf("Nhap so luong giao dich: "); 
        scanf("%d", &slYeuCau);
        
        if (hd.loaiHD == 2 && slYeuCau > spTrongKho->data.soLuongTon) {
            printf("[-] Khong du hang trong kho de xuat! (Thieu %d %s)\n", 
                   slYeuCau - spTrongKho->data.soLuongTon, spTrongKho->data.donViTinh);
        } else {
            NodeChiTietHoaDon* newCT = (NodeChiTietHoaDon*)malloc(sizeof(NodeChiTietHoaDon));
            strcpy(newCT->maSP, spTrongKho->data.maSP);
            strcpy(newCT->tenSP, spTrongKho->data.tenSP);
            newCT->soLuong = slYeuCau;

            LichSu lsMoi;
            strcpy(lsMoi.maSP, spTrongKho->data.maSP);
            lsMoi.soLuong = slYeuCau;
            strcpy(lsMoi.ngayGiaoDich, "20/06/2026"); 

            if (hd.loaiHD == 1) {
                newCT->donGia = spTrongKho->data.giaNhap;
                spTrongKho->data.soLuongTon += slYeuCau;
                strcpy(lsMoi.loaiGiaoDich, "NHAP");
                lsMoi.donGiaGD = spTrongKho->data.giaNhap;
            } else {
                newCT->donGia = spTrongKho->data.giaXuat;
                spTrongKho->data.soLuongTon -= slYeuCau;
                strcpy(lsMoi.loaiGiaoDich, "XUAT");
                lsMoi.donGiaGD = spTrongKho->data.giaXuat;
            }

            newCT->next = hd.danhSachSP;
            hd.danhSachSP = newCT;
            
            hd.tongTien += (newCT->soLuong * newCT->donGia);
            // Ð? S?A: Ð?i dSachLS thành danhSachLS cho kh?p tham s? truy?n vào
            themVaoCuoiLS(danhSachLS, lsMoi); 
            
            printf("[+] Da them vao hoa don va ghi nhan vao RAM thanh cong.\n");
            
            if (spTrongKho->data.soLuongTon < spTrongKho->data.nguongToiThieu) {
                printf("[!] CANH BAO: San pham %s hien tai chi con %d %s (Duoi muc toi thieu %d)!\n",
                       spTrongKho->data.tenSP, spTrongKho->data.soLuongTon, spTrongKho->data.donViTinh, spTrongKho->data.nguongToiThieu);
            }
        }
        printf("Tiep tuc them san pham vao hoa don nay? (y/n): ");
        scanf(" %c", &tiepTuc);
    }

    printf("\n==================================================\n");
    printf("                HOA DON CHI TIET \n");
    printf("Ma HD: %s\n", hd.maHD);
    printf("-------------------------------------------------------------------------------------\n");
    printf("%-10s | %-15s | %-6s | %-12s | %-12s\n", "Ma SP", "Ten SP", "SL", "Don Gia GD", "Thanh Tien");
    printf("-------------------------------------------------------------------------------------\n");
    
    NodeChiTietHoaDon* chay = hd.danhSachSP;
    while (chay != NULL) {
        printf("%-10s | %-15s | %-6d | %-12.0f | %-12.0f\n",
               chay->maSP, chay->tenSP, chay->soLuong, chay->donGia, chay->soLuong * chay->donGia);
        
        NodeChiTietHoaDon* tamXoa = chay;
        chay = chay->next;
        free(tamXoa); 
    }
    printf("-------------------------------------------------------------------------------------\n");
    printf("TONG TIEN HOA DON: %.0f VND\n", hd.tongTien);
    printf("==================================================\n");
    printf("[!] Luu y: Du lieu tam thoi cap nhat tren RAM. Vui long ghi file de thuc hien luu tru vinh vien.\n");
}
