// EEEm  Copyright (C) 2026  João Pedro Alves Pinto
// This program comes with ABSOLUTELY NO WARRANTY. This is
// free software, and you are welcome to redistribute it
// under certain conditions; for details, see LICENSE file.
//
// ----------------------------------------------------------------------------
// File: main.c
// ----------------------------------------------------------------------------
//
// This is the monitor tool for EEEm, or `eeemmo`. Access to its different
// functionalities is done through flags. Commands are interpreted as the
// prompt appears.

#include <ctype.h>
#include <libgen.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "eeem.h"
#include "result.h"
#include "steppers/ee.h"

int main(int argc, char* argv[])
{
    // Default simulation configuration.
    struct EEEm_Config config = EEEm_create_ee_config();
    struct EEEm_Result result = EEEm_create_state(config);

    if (!(result.e == EEEm_Success)) {
        return 1;
    }

    // Parse flags.
    {
        int opt;

        while ((opt = getopt(argc, argv, "duhaD")) != -1) {
            switch (opt) {
            case 'd':
                // is_disassembly = true;
                break;
            case 'h':
                fprintf(stderr, "Usage: %s [-d] <ROM> [<other ROMs>]\n",
                    basename(argv[0]));
                return 0;
            case '?':
                if (isprint(optopt))
                    fprintf(stderr, "Unknown option -%c.\n", optopt);
                else
                    fprintf(stderr, "Unknown option `-\\x%x'.\n", optopt);
                return 1;
            default:
                abort();
            }
        }
    }

    // Setup.
    if (optind >= argc) {
        fprintf(stderr, "No image was provided. Pass the ROM you "
                        "wish to run after all flags. Run with the '-h' flag for "
                        "help.\n");
        return 1;
    }

    FILE* rom = fopen(argv[optind], "rb");
    size_t rom_size = 0;

    if (!rom) {
        perror("fopen");
        return 1;
    }

    fseek(rom, 0L, SEEK_END);
    rom_size = ftell(rom);
    rewind(rom);

    if (rom_size == 0) {
        fprintf(stderr, "Empty file encountered; exiting. Provide a non empty "
                        "image, please.\n");
        return 1;
    }

    if (feof(rom)) {
        fprintf(stderr, "Unexpected end of ROM file. Exiting.\n");
        return 1;
    } else if (ferror(rom)) {
        perror("Error reading ROM file");
        return 1;
    }

    // TODO: Read ROM here.
    fclose(rom);

    // TODO: Launch simulation prompt.
    // TODO: Multithread this.

    return 0;
}
