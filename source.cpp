#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>

#include <npy/npz.h>

namespace
{
    int test_file(std::filesystem::path &input_path)
    {
        if (!std::filesystem::exists(input_path))
        {
            std::cerr << input_path << " does not exist";
            return 1;
        }

        try
        {
            std::shared_ptr<std::ifstream> input_path_stream = std::make_shared<std::ifstream>(input_path);
            npy::inpzstream npz_stream(input_path_stream);

            for (auto &filename : npz_stream.keys())
            {
                npy::header_info header_info = npz_stream.peek(filename);
                auto values = npz_stream.read<float>(filename);
            }
        }
        catch (const std::exception &ex)
        {
            std::cerr << ex.what() << std::endl;
            return 1;
        }

        return 0;
    }
}

int main(int argc, const char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "libnpy-crc-mismatch <path to data directory>" << std::endl;
        return 1;
    }

    std::filesystem::path data_dir(argv[1]);

    std::filesystem::path uncompressed_path(data_dir / "sample_data.npz");
    if (test_file(uncompressed_path))
    {
        std::cout << "Error processing uncompressed file" << std::endl;
    }
    else
    {
        std::cout << "Uncompressed file processed successfully." << std::endl;
    }

    std::filesystem::path compressed_path(data_dir / "sample_data_compressed.npz");
    if (test_file(compressed_path))
    {
        std::cout << "Error processing compressed file" << std::endl;
    }
    else
    {
        std::cout << "Compressed file processed successfully." << std::endl;
    }

    return 0;
}