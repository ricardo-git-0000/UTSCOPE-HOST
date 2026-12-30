#!/usr/bin/env python3
"""@package main_Trigger.py

"""
import msvcrt
import apiut
import os

try:
    APIUT = apiut.C_APIUT()

    # -----------------------------------------------------------------------------
    # OPEN DIFRASCOPE/AIRSCOPE

    # Enables/disables hardware: (0) DifraScope/AirScope Hardware is not necessary, the library generates a synthetic signal
    #                            (1) DifraScope/AirScope Hardware is necessary
    if APIUT.UT_SetNoHardware(1) < 0: exit(-1)

    # Open communication with AirScope
    if APIUT.UT_OpenSys("192.168.2.10", 5001, 6008) < 0: exit(-1)

    # -----------------------------------------------------------------------------
    # ACQUISITION SETUP: To configure the acquisition parameters, you can use the UT_SetXXX() functions or if you have
    # any file config (.UTC), you can use the setup functions UT_LoadFileConfig() function to load the acquisition parameters.

    # __________________________________________________________________________
    # UT PARAMETERS

    if APIUT.UT_LoadFileConfig("config.utc") < 0: exit(-1)
    if APIUT.UT_PrintFileConfig("config.txt") < 0: exit(-1)

    # ----------------------------------------------------------------------------
    # ACQUISITION LOOP

    print("\r\n   'a'/'A' Key: ACQUIRE")
    print("\r   Other key:   EXIT")

    n_ch = APIUT.UT_GetVirtualChannelsNumber()
    end_app = False
    n_trigger = 0;
    while not end_app:

        if msvcrt.kbhit():

            chr = ord(msvcrt.getch())
            if chr == ord('a') or chr == ord('A'):

                # Trigger and Acquisition UT Data
                print("\r\n   {0:d}. SOFTWARE TRIGGERING ...".format(n_trigger), end="", flush=True)
                if APIUT.UT_Trigger() < 0: exit(-1)

                # For each virtual channel, read acquisition data.
                for i in range(n_ch):
                    print("\r\n   READING LAST A-SCAN DATA -> Virtual Channel {0:d}...".format(i), end="", flush=True)
                    result, data, n_data, index_trigger, index_auxiliar = APIUT.UT_GetBufferAScanLastData(i)
                    if result < 0:
                        end_app = True
                    else:
                        print(" {0:d} samples - index_trigger({1:d}) - index_auxiliar({2:d})".format(n_data, index_trigger, index_auxiliar), end="", flush=True)

                n_trigger = n_trigger + 1

                print("\r\n   'a'/'A' Key: ACQUIRE")
                print("\r   Other key:   EXIT")

            else:
                end_app = True

finally:

    # -----------------------------------------------------------------------------
    # CLOSE DIFRACOPE/AIRSCOPE

    print("\r\nClosing System... ")
    APIUT.UT_CloseSys()
    print("OK")
    del APIUT
