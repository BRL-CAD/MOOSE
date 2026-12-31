/*
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
 * SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER
 * RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF
 * CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN
 * CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

#include <stdio.h>
#include <string.h>

#include <brlcad/C/vectorList.h>


static int IterateCallback
(
    BrlVectorListElement element,
    void*                userdata
) {
    if (userdata != 0) {
        int* ret = (int*)userdata;

        *ret = 0;

        if (BrlVectorListElementType(element) == BrlVectorListElementElementTypePointDraw) {
            BrlVector3D point = BrlVectorListPointDrawPoint(element);
            double      x     = BrlVector3DX(point);
            double      y     = BrlVector3DY(point);
            double      z     = BrlVector3DZ(point);

            if (x != 1.)
                fprintf(stderr, "BrlVectorListPointDraw x coordinate should be 1., but is %f\n", x);
            else if (y != 2.)
                fprintf(stderr, "BrlVectorListPointDraw x coordinate should be 2., but is %f\n", y);
            else if (z != 3.)
                fprintf(stderr, "BrlVectorListPointDraw x coordinate should be 3., but is %f\n", z);
            else
                *ret = 1;
        }
        else
            fprintf(stderr, "Wrong BrlVectorListElementType in BrlVectorListCallback\n");
    }
    else
        fprintf(stderr, "Missing userdata in BrlVectorListCallback\n");

    return 1;
}


int main
(
    int   argc,
    char* argv[]
) {
    int ret = 1;

    if ((argc < 2) || (argv[1] == 0))
        printf("Usage: %s <test type>", argv[0]);
    else {
        if (strcmp(argv[1], "iterate") == 0) {
            BrlVectorList vectorList = BrlNewVectorList();

            if (vectorList != 0) {
                BrlVectorListPointDraw pointDraw = BrlNewVectorListPointDrawAsPoint(1., 2., 3.);

                if (pointDraw != 0) {
                    if (BrlVectorListAppend(vectorList, pointDraw)) {
                        int callbackRet = 0;

                        BrlVectorListIterate(vectorList, IterateCallback, &callbackRet);

                        if (callbackRet == 1)
                            ret = 0;
                        else
                            fprintf(stderr, "Error in BrlVectorListIterate\n");
                    }
                    else
                        fprintf(stderr, "Could not append BrlVectorListElement to BrlVectorList\n");

                    BrlDeleteHandle(pointDraw);
                }
                else
                    fprintf(stderr, "Could not create BrlVectorListPointDraw\n");

                BrlDeleteHandle(vectorList);
            }
            else
                fprintf(stderr, "Could not create BrlVectorList\n");
        }
        else
            fprintf(stderr, "Unknown test type: %s\n", argv[1]);
    }

    return ret;
}
