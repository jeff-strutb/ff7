#include "game.h"

/* @draft 0x00699D60 ff7 func_00699D60 */
void func_00699D60(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    int local_38j;
    S_00428FFC_mC *local_34i;
    int unused_30a[7];
    S_00428FFC_mC *local_14e;
    S_00428FFC_mC *local_10c;
    s8 *local_Ch;
    S_006AC677_m1C *local_8g;
    S_006AC677_m1C *local_4i;

    if (arg1) {
        local_4i = func_006AC88E(0, arg0);
        if (local_4i) {
            local_Ch = func_006AC93A(0, local_4i);
            if (*local_Ch) {
                local_8g = func_006AC88E(0, (S_00428FFC_mC *)local_Ch);
                if (local_8g) {
                    local_Ch = func_006AC93A(0, local_8g);
                    if (*local_Ch) {
                        local_10c = (S_00428FFC_mC *)atoi((int)local_Ch);
                        arg1->f954 = local_10c;
                    }
                    local_Ch = func_006AC93A(1, local_8g);
                    if (*local_Ch) {
                        local_14e = (S_00428FFC_mC *)atoi((int)local_Ch);
                        arg1->f958 = local_14e;
                    }
                    local_Ch = func_006AC93A(2, local_8g);
                    if (*local_Ch) {
                        if (!_strcmpi((int)local_Ch, D_00907D40)) {
                            arg1->f968 = 1;
                        }
                        if (!_strcmpi((int)local_Ch, D_00907D44)) {
                            arg1->f968 = 0;
                        }
                    }
                    local_Ch = func_006AC93A(3, local_8g);
                    if (*local_Ch) {
                        if (!_strcmpi((int)local_Ch, D_00907D48)) {
                            arg1->f988 = 1;
                        }
                        if (!_strcmpi((int)local_Ch, D_00907D4C)) {
                            arg1->f988 = 0;
                        }
                    }
                    arg1->f988 = 0;
                    local_Ch = func_006AC93A(4, local_8g);
                    if (*local_Ch) {
                        if (!_strcmpi((int)local_Ch, D_00907D50)) {
                            arg1->f96C = 1;
                        } else {
                            arg1->f96C = 0;
                        }
                    }
                    local_Ch = func_006AC93A(5, local_8g);
                    if (*local_Ch) {
                        if (!_strcmpi((int)local_Ch, D_00907D54)) {
                            arg1->f964 = 1;
                        } else {
                            arg1->f964 = 0;
                        }
                    }
                    local_Ch = func_006AC93A(6, local_8g);
                    if (*local_Ch) {
                        if (!_strcmpi((int)local_Ch, D_00907D58)) {
                            arg1->f948 = 1;
                        } else {
                            arg1->f948 = 0;
                        }
                    }
                    local_Ch = func_006AC93A(7, local_8g);
                    if (*local_Ch) {
                        if (!_strcmpi((int)local_Ch, D_00907D5C)) {
                            arg1->f94C = 1;
                        } else {
                            arg1->f94C = 0;
                        }
                    }
                    local_Ch = func_006AC93A(8, local_8g);
                    if (*local_Ch) {
                        if (!_strcmpi((int)local_Ch, D_00907D60)) {
                            arg1->f984 = 1;
                        } else {
                            arg1->f984 = 0;
                        }
                    }
                    local_Ch = func_006AC93A(9, local_8g);
                    if (*local_Ch) {
                        if (!_strcmpi((int)local_Ch, D_00907D64)) {
                            arg1->fA60 = 0;
                        }
                        if (!_strcmpi((int)local_Ch, D_00907D68)) {
                            arg1->fA60 = 1;
                        }
                        if (!_strcmpi((int)local_Ch, D_00907D6C)) {
                            local_Ch = func_006AC93A(13, local_8g);
                            if (*local_Ch) {
                                arg1->fA60 = 2;
                                arg1->fA64 = func_0065FE14(local_Ch);
                                func_00666570(2, (S_00666570_C *)(int)&local_38j);
                                local_34i = arg1->fA64;
                                if (func_00666595((S_00666595_8 *)(int)&local_38j, arg1)) {
                                } else {
                                    arg1->fA60 = 1;
                                }
                            }
                        }
                    }
                    local_Ch = func_006AC93A(10, local_8g);
                    if (*local_Ch) {
                        if (!_strcmpi((int)local_Ch, D_00907D70)) {
                            arg1->f838 = 1;
                        } else {
                            arg1->f838 = 0;
                        }
                    }
                    local_Ch = func_006AC93A(11, local_8g);
                    if (*local_Ch) {
                        if (!_strcmpi((int)local_Ch, D_00907D74)) {
                            arg1->f834 = 1;
                        } else {
                            arg1->f834 = 0;
                        }
                    }
                    local_Ch = func_006AC93A(12, local_8g);
                    if (*local_Ch) {
                        if (!_strcmpi((int)local_Ch, D_00907D78)) {
                            arg1->fA30 = 1;
                        } else {
                            arg1->fA30 = 0;
                        }
                    }
                    func_006AC62D(local_8g);
                }
            }
            func_006AC62D(local_4i);
        }
    }
}
