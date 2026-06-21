#ifndef SANPHAM_H
#define SANPHAM_H

typedef struct NodeLichSu NodeLichSu;

typedef struct {
    char maSP[10];          
    char tenSP[50];         
    char loaiHang[30];      
    char donViTinh[20];     
    int soLuongTon;         
    int nguongToiThieu;     
    double giaNhap;         
    double giaXuat;         
} SanPham;

typedef struct NodeSanPham {
    SanPham data;
    struct NodeSanPham* next;
} NodeSanPham;

typedef struct NodeChiTietHoaDon {
    char maSP[10];
    char tenSP[50];
    int soLuong;
    double donGia;          
    struct NodeChiTietHoaDon* next;
} NodeChiTietHoaDon;

typedef struct {
    char maHD[10];          
    int loaiHD;             
    char noiGiaoNhan[50];   
    NodeChiTietHoaDon* danhSachSP; 
    double tongTien;        
} HoaDon;

NodeSanPham* taoNodeSanPham(SanPham spMoi);
void themVaoCuoiSP(NodeSanPham** head, SanPham spMoi);
NodeSanPham* timKiemSanPham(NodeSanPham* head, const char* maSP);
void giaiPhongSP(NodeSanPham** head);

void docFileSanPham(NodeSanPham** head, const char* tenFile);
void ghiFileSanPham(NodeSanPham* head, const char* tenFile);

void inDanhSachSP(NodeSanPham* head);
void inSanPhamSapHetHang(NodeSanPham* head); // Li?t kê s?n ph?m s?p h?t hàng
void giaoDienTimKiemSP(NodeSanPham* head);    // H? tr? t?m ki?m t? menu main

void xulyHoadonSP(NodeSanPham** head, NodeLichSu** danhSachLS, int loaiGiaoDich);

#endif // SANPHAM_H
