#ifndef _QRCODEIMAGE_H_
#define _QRCODEIMAGE_H_

#include <pgmspace.h>

// Đây là ví dụ kích thước 150x150. 
// Cần thay thế mảng này bằng mảng hex thực tế từ ảnh QR của bạn.
const uint16_t qrCodeImage[22500] PROGMEM = {
    0x0000, 0xFFFF, // ... Dữ liệu ảnh thực tế ...
    // ... Copy mảng hex ảnh QR của bạn vào đây ...
};

#endif