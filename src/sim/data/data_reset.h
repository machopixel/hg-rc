/* Data_ResetAll (data_reset.c, kept by hand): every writable named data object back to
   its starting value. Crt_StartUp calls it first, at every sim start: the original got fresh data from each load of
   HGSIM.DLL, our named data lives in HG.exe and is not reloaded. The first call (the first sim start of the process)
   takes the starting values from the objects themselves. */
#ifndef HG_SIM_DATA_DATA_RESET_H
#define HG_SIM_DATA_DATA_RESET_H

void Data_ResetAll(void);

#endif
