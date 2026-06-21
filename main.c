#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "LichSu.h"   
#include "SanPham.h"  

const char* FILE_SAN_PHAM = "KhoSanPham.txt";
const char* FILE_LICH_SU = "LichSuGiaoDich.txt";

int main() {
    NodeSanPham* danhSachSP = NULL;
    NodeLichSu* danhSachLS = NULL;

    printf("=== DANG KET NOI CO SO DU LIEU ===\n");
    docFileSanPham(&danhSachSP, FILE_SAN_PHAM);
    docFileLichSu(&danhSachLS, FILE_LICH_SU);

    int luaChon;
    do {
        printf("\n==================================================\n");
        printf("   HE THONG QUAN LY KHO HANG - CHU DE 3 (MENU)   \n");
        printf("==================================================\n");
        printf("1. Xem danh muc san pham & Gia tri ton kho hien tai\n");
        printf("2. Cho phep TIM KIEM san pham (Theo Ma SP)\n");
        printf("3. LIET KE danh sach san pham sap het hang (< Nguong)\n");
        printf("4. Lap hoa don NHAP KHO (Tang so luong ton)\n");
        printf("5. Lap hoa don XUAT KHO (Giam so luong ton & Kiem tra)\n");
        printf("6. Xem toan bo nhat ky lich su giao dich\n");
        printf("7. BAO CAO: Nhat ky nhap kho, xuat kho trong ky (Thang)\n");
        printf("8. LUU DU LIEU: Ghi nhan thay doi xuong File text\n");
        printf("0. KET THUC chuong trinh\n");
        printf("--------------------------------------------------\n");
        printf("Nhap lua chon cua ban (0-8): ");
        scanf("%d", &luaChon);
        getchar();

        switch (luaChon) {
            case 1:
                inDanhSachSP(danhSachSP);
                break;
            case 2:
                giaoDienTimKiemSP(danhSachSP);
                break;
            case 3:
                inSanPhamSapHetHang(danhSachSP);
                break;
            case 4:
                xulyHoadonSP(&danhSachSP, &danhSachLS, 1);
                break;
            case 5:
                xulyHoadonSP(&danhSachSP, &danhSachLS, 2);
                break;
            case 6:
                inDanhSachLichSu(danhSachLS);
                break;
            case 7:
                inNhatKyTheoThang(danhSachLS);
                break;
            case 8:
                printf("\n[+] Dang tien hanh dong bo xuong file text...\n");
                ghiFileSanPham(danhSachSP, FILE_SAN_PHAM);
                ghiFileLichSu(danhSachLS, FILE_LICH_SU);
                break;
            case 0:
                printf("\n[-] Dang chuan bi thoat he thong an toan...\n");
                break;
            default:
                printf("[-] Lua chon khong hop le! Vui long nhap lai tu 0 den 8.\n");
        }
    } while (luaChon != 0);

    printf("\n=== HE THONG GIAI PHONG BO NHO KHO ===\n");
    giaiPhongSP(&danhSachSP);
    giaiPhongLS(&danhSachLS);

    printf("\n[+] He thong dong hop le. Hoan thanh do an chu de 3!\n");
    return 0;
}
