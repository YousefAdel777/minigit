#include "compression.h"
using namespace std;

bool compressToFile(string content, string filePath) {
    z_stream defstream{};
    defstream.zalloc = Z_NULL;
    defstream.zfree = Z_NULL;
    defstream.opaque = Z_NULL;

    defstream.avail_in = static_cast<uInt>(content.size());
    defstream.next_in = (Bytef*)content.data();

    vector<unsigned char> outBuffer(compressBound(content.size()));

    defstream.avail_out = outBuffer.size();
    defstream.next_out = outBuffer.data();

    if (deflateInit(&defstream, Z_DEFAULT_COMPRESSION) != Z_OK) {
        cerr << "deflateInit failed\n";
        return false;
    }

    if (deflate(&defstream, Z_FINISH) != Z_STREAM_END) {
        cerr << "deflate failed\n";
        deflateEnd(&defstream);
        return false;
    }

    deflateEnd(&defstream);
    ofstream out(filePath, ios::binary);
    if (!out) {
        cerr << "Failed to open output file.\n";
        return false;
    }

    out.write(reinterpret_cast<char*>(outBuffer.data()), defstream.total_out);
    out.close();
    return true;
}

string decompressFile(string filePath) {
    ifstream file(filePath, ios::binary);
    if (file.is_open()) {
        vector<string> result;
        uLongf decompressedSize = 8192;
        vector<unsigned char> decompressed(decompressedSize);
        vector<unsigned char> compressedData((istreambuf_iterator<char>(file)), {});
        file.close();
        int res = uncompress(decompressed.data(), &decompressedSize, compressedData.data(), compressedData.size());
        if (res != Z_OK) {
            throw runtime_error("Decompression failed.");
        }
        string decompressedStr(reinterpret_cast<const char *>(decompressed.data()), decompressedSize);
        return decompressedStr;
    }
    else {
        throw runtime_error("Failed to find file.");
    }
}
