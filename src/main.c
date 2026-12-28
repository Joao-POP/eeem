/* EEEm  Copyright (C) 2026  João Pedro Alves Pinto
 * This program comes with ABSOLUTELY NO WARRANTY. This is
 * free software, and you are welcome to redistribute it
 * under certain conditions; for details, see LICENSE file.
 *
 * This is the main CLI tool for EEEm. Access to its different
 * functionalities is done through flags. Configuration is made
 * passing a JSON file as input.
 */

#include "eeem.h"

int main(int argc, char* argv[])
{
    // Default simulation configuration.
    struct EEEm_Config config = {
        .ram_size = 16384,
        .clock_frequency = 2000000,
    };

    // Flags.
    //bool is_disassembly = false;
    struct EEEm_FmtConfig fmt = { false };

    {
        int opt;

        while ((opt = getopt(argc, argv, "duhaD")) != -1) {
            switch (opt) {
            case 'd':
                //is_disassembly = true;
                break;
            case 'u':
                fmt.is_uppercase = true;
                break;
            case 'h':
                fprintf(stderr, "Usage: %s [-d] <ROM> [<other ROMs>]\n",
                    basename(argv[0]));
                return 0;
            case 'D':
                fmt.is_address_decimal = true;
            case 'a':
                fmt.is_address_visible = true;
                break;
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

    // TODO: Implement actual bank switching later.
    if (rom_size > config.ram_size) {
        fprintf(stderr, "Cannot copy ROM larger than RAM size (%zu > %zu).\n",
            rom_size, config.ram_size);
        return 1;
    }

    struct EEEm_State state = {};

    if (EEEm_setup(config, &state) == EEEm_FailedToAllocRamBlock) {
        fprintf(stderr, "Could not allocate RAM block. Exiting.\n");
        return 1;
    }

    fread(state.ram_block, 1, rom_size, rom);

    if (feof(rom)) {
        fprintf(stderr, "Unexpected end of ROM file. Exiting.\n");
        return 1;
    } else if (ferror(rom)) {
        perror("Error reading ROM file");
        return 1;
    }

    fclose(rom);

    // TODO: Launch simulation prompt.
    // TODO: Multithread this.

    while (true) {
        EEEm_step(&state);
        sleep(1);
    }

    return 0;
}
