/* Makes film_dxbc.h: film.hlsl through Windows' own shader compiler, so that the game need not do it at every start
 * (half a second). Run on Windows after build.py; until then the game compiles a changed film.hlsl itself.
 *   x86_64-w64-mingw32-gcc -O2 dxbc.c -o dxbc.exe      dxbc.exe > film_dxbc.h */
#include <windows.h>
#include <d3dcompiler.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "film_shader.h"

int main(void)
{
    static const char *const entry[] = {"transform","multiply","gather","point1","join","finish"};
    HMODULE dll = LoadLibraryA("d3dcompiler_47.dll");
    pD3DCompile compile = dll ? (pD3DCompile)(void *)GetProcAddress(dll,"D3DCompile") : NULL;
    if (!compile)
        return 1;
    printf("/* From film.hlsl via dxbc.c. */\n#define FILM_DXBC_OF 0x%08xu\n",FILM_HLSL_SUM);
    for (int i=0; i<6; i++) {
        ID3DBlob *code = NULL, *err = NULL;
        if (FAILED(compile(film_hlsl,strlen(film_hlsl),"film.hlsl",NULL,NULL,entry[i],"cs_5_0",
                           D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&code,&err))) {
            fprintf(stderr,"%s: %s\n",entry[i],err ? (const char *)err->lpVtbl->GetBufferPointer(err) : "failed");
            return 1;
        }
        const uint32_t *w = code->lpVtbl->GetBufferPointer(code);
        size_t n = code->lpVtbl->GetBufferSize(code)/4;
        printf("static const uint32_t film_dxbc_%s[] = {\n",entry[i]);
        for (size_t k=0; k<n; k++)
            printf("%s0x%08x,%s",k%8 ? "" : "    ",w[k],k%8==7 || k==n-1 ? "\n" : "");
        printf("};\n");
    }
    return 0;
}
