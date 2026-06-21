#ifndef LICHSU_H
#define LICHSU_H

typedef struct {
    char maSP[10];          
    char loaiGiaoDich[10];  
    int soLuong;            
    double donGiaGD;        
    char ngayGiaoDich[30];  
} LichSu;

typedef struct NodeLichSu {
    LichSu data;
    struct NodeLichSu* next;
} NodeLichSu;

NodeLichSu* taoNodeLichSu(LichSu lsMoi);
void themVaoCuoiLS(NodeLichSu** head, LichSu lsMoi);
void giaiPhongLS(NodeLichSu** head);

void docFileLichSu(NodeLichSu** head, const char* tenFile);
void ghiFileLichSu(NodeLichSu* head, const char* tenFile);

void inDanhSachLichSu(NodeLichSu* head);
void inNhatKyTheoThang(NodeLichSu* head); 

#endif // LICHSU_H
