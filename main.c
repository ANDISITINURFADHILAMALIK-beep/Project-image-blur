#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <stdio.h>
#include <stdlib.h>

/**
 * Fungsi Konvolusi 2D untuk Blurring
 */
void apply_blur(unsigned char* in, unsigned char* out, int w, int h, int c, int k_size) {
    int r = k_size / 2; // Radius kernel

    // Loop Y: baris
    for (int y = 0; y < h; y++) {
        // Loop X: kolom
        for (int x = 0; x < w; x++) {
            // Loop channel (RGB)
            for (int ch = 0; ch < c; ch++) {
                float sum = 0;
                int count = 0;

                // Loop kernel
                for (int ky = -r; ky <= r; ky++) {
                    for (int kx = -r; kx <= r; kx++) {
                        int py = y + ky;
                        int px = x + kx;

                        // Cek batas gambar
                        if (px >= 0 && px < w && py >= 0 && py < h) {
                            sum += in[(py * w + px) * c + ch];
                            count++;
                        }
                    }
                }

                // Simpan hasil rata-rata
                out[(y * w + x) * c + ch] = (unsigned char)(sum / count);
            }
        }
    }
}

int main() {
    char *input_image = "input.jpg";
    char *output_image = "output_blur.jpg";

    int width, height, channels;
    int kernel_size = 15; // Semakin besar, semakin blur

    // 1. Load gambar
    unsigned char *img = stbi_load(input_image, &width, &height, &channels, 0);
    if (img == NULL) {
        printf("Error: Gagal memuat gambar %s\n", input_image);
        return 1;
    }

    printf("Memproses gambar: %dx%d dengan %d channel...\n", width, height, channels);

    // 2. Alokasi memori
    unsigned char *img_out = (unsigned char *)malloc(width * height * channels);

    // 3. Blur
    apply_blur(img, img_out, width, height, channels, kernel_size);

    // 4. Simpan hasil
    stbi_write_jpg(output_image, width, height, channels, img_out, 100);
    printf("Selesai! Disimpan sebagai: %s\n", output_image);

    // 5. Free memory
    stbi_image_free(img);
    free(img_out);

    return 0;
}