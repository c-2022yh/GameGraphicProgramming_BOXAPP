#include <windows.h>
#include <DirectXMath.h>
#include <iostream>
#include <chrono>
#include <vector>

using namespace DirectX;
using namespace std::chrono;

// Benchmark 1: Complex Vector Operations (Dot Product Chain)
void benchmarkDotProductChain() {
    const size_t ARRAY_SIZE = 50000000;  // 50 million vectors
    std::vector<XMFLOAT4> vec1Array(ARRAY_SIZE);
    std::vector<XMFLOAT4> vec2Array(ARRAY_SIZE);
    std::vector<float> resultArray(ARRAY_SIZE);

    // Initialize
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        vec1Array[i] = { 1.0f + i * 0.0001f, 2.0f + i * 0.0001f, 3.0f + i * 0.0001f, 1.0f };
        vec2Array[i] = { 2.0f + i * 0.0001f, 3.0f + i * 0.0001f, 4.0f + i * 0.0001f, 1.0f };
    }

    // XMFLOAT4 approach (scalar dot product)
    auto start = high_resolution_clock::now();
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        resultArray[i] = vec1Array[i].x * vec2Array[i].x + vec1Array[i].y * vec2Array[i].y + vec1Array[i].z * vec2Array[i].z + vec1Array[i].w * vec2Array[i].w;
    }
    auto end = high_resolution_clock::now();
    auto duration_float = duration_cast<milliseconds>(end - start);

    std::cout << "XMFLOAT4 dot product result sample: " << resultArray[0] << std::endl;
    std::cout << "XMFLOAT4 dot product time: " << duration_float.count() << " milliseconds" << std::endl;

    // XMVECTOR approach (SIMD dot product)
    start = high_resolution_clock::now();
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        XMVECTOR v1 = XMLoadFloat4(&vec1Array[i]);
        XMVECTOR v2 = XMLoadFloat4(&vec2Array[i]);
        XMVECTOR dot = XMVector4Dot(v1, v2);
        XMStoreFloat(&resultArray[i], dot);
    }
    end = high_resolution_clock::now();
    auto duration_vector = duration_cast<milliseconds>(end - start);

    std::cout << "XMVECTOR dot product result sample: " << resultArray[0] << std::endl;
    std::cout << "XMVECTOR dot product time: " << duration_vector.count() << " milliseconds" << std::endl;
    std::cout << "Speedup: " << static_cast<double>(duration_float.count()) / duration_vector.count() << "x\n" << std::endl;
}

// Benchmark 2: Quaternion Operations (Normalize + Multiply Chain)
void benchmarkQuaternionOps() {
    const size_t ARRAY_SIZE = 50000000;  // 50 million quaternions (XMFLOAT4)
    std::vector<XMFLOAT4> quatArray(ARRAY_SIZE);
    std::vector<XMFLOAT4> resultArray(ARRAY_SIZE);

    // Initialize with normalized quaternions
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        float x = 0.1f + i * 0.00001f, y = 0.2f + i * 0.00001f, z = 0.3f + i * 0.00001f, w = 0.8f;
        float len = sqrtf(x*x + y*y + z*z + w*w);
        quatArray[i] = { x/len, y/len, z/len, w/len };
    }

    // XMFLOAT4 approach (scalar quaternion normalization)
    auto start = high_resolution_clock::now();
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        float len = sqrtf(quatArray[i].x * quatArray[i].x + quatArray[i].y * quatArray[i].y + 
                          quatArray[i].z * quatArray[i].z + quatArray[i].w * quatArray[i].w);
        if (len > 0) {
            resultArray[i] = { quatArray[i].x / len, quatArray[i].y / len, 
                               quatArray[i].z / len, quatArray[i].w / len };
        } else {
            resultArray[i] = quatArray[i];
        }
    }
    auto end = high_resolution_clock::now();
    auto duration_float = duration_cast<milliseconds>(end - start);

    std::cout << "XMFLOAT4 quaternion normalize result sample: " << resultArray[0].x << ", " << resultArray[0].w << std::endl;
    std::cout << "XMFLOAT4 quaternion time: " << duration_float.count() << " milliseconds" << std::endl;

    // XMVECTOR approach (SIMD quaternion normalization)
    start = high_resolution_clock::now();
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        XMVECTOR quat = XMLoadFloat4(&quatArray[i]);
        quat = XMQuaternionNormalize(quat);
        XMStoreFloat4(&resultArray[i], quat);
    }
    end = high_resolution_clock::now();
    auto duration_vector = duration_cast<milliseconds>(end - start);

    std::cout << "XMVECTOR quaternion normalize result sample: " << resultArray[0].x << ", " << resultArray[0].w << std::endl;
    std::cout << "XMVECTOR quaternion time: " << duration_vector.count() << " milliseconds" << std::endl;
    std::cout << "Speedup: " << static_cast<double>(duration_float.count()) / duration_vector.count() << "x\n" << std::endl;
}

// Benchmark 3: Vector Normalize + Length Chain
void benchmarkNormalizeAndLength() {
    const size_t ARRAY_SIZE = 50000000;  // 50 million vectors
    std::vector<XMFLOAT4> vectorArray(ARRAY_SIZE);
    std::vector<XMFLOAT4> resultArray(ARRAY_SIZE);
    std::vector<float> lengthArray(ARRAY_SIZE);

    // Initialize
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        vectorArray[i] = { 1.0f + i * 0.0001f, 2.0f + i * 0.0001f, 3.0f + i * 0.0001f, 4.0f + i * 0.0001f };
    }

    // XMFLOAT4 approach (scalar normalize + length)
    auto start = high_resolution_clock::now();
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        float lenSq = vectorArray[i].x * vectorArray[i].x + vectorArray[i].y * vectorArray[i].y +
            vectorArray[i].z * vectorArray[i].z + vectorArray[i].w * vectorArray[i].w;
        float len = sqrtf(lenSq);
        lengthArray[i] = len;
        if (len > 0) {
            resultArray[i] = { vectorArray[i].x/len, vectorArray[i].y/len, vectorArray[i].z/len, vectorArray[i].w/len };
        }
    }
    auto end = high_resolution_clock::now();
    auto duration_float = duration_cast<milliseconds>(end - start);

    std::cout << "XMFLOAT4 normalize+length result: len=" << lengthArray[0] << ", normal=" << resultArray[0].x << std::endl;
    std::cout << "XMFLOAT4 normalize+length time: " << duration_float.count() << " milliseconds" << std::endl;

    // XMVECTOR approach (SIMD normalize + length)
    start = high_resolution_clock::now();
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        XMVECTOR vec = XMLoadFloat4(&vectorArray[i]);
        XMVECTOR normalized = XMVector4Normalize(vec);
        XMVECTOR len = XMVector4Length(vec);
        XMStoreFloat4(&resultArray[i], normalized);
        XMStoreFloat(&lengthArray[i], len);
    }
    end = high_resolution_clock::now();
    auto duration_vector = duration_cast<milliseconds>(end - start);

    std::cout << "XMVECTOR normalize+length result: len=" << lengthArray[0] << ", normal=" << resultArray[0].x << std::endl;
    std::cout << "XMVECTOR normalize+length time: " << duration_vector.count() << " milliseconds" << std::endl;
    std::cout << "Speedup: " << static_cast<double>(duration_float.count()) / duration_vector.count() << "x\n" << std::endl;
}

// Benchmark 4: Cross Product Operations
void benchmarkCrossProduct() {
    const size_t ARRAY_SIZE = 25000000;  // 50 million vector pairs
    std::vector<XMFLOAT4> vec1Array(ARRAY_SIZE);
    std::vector<XMFLOAT4> vec2Array(ARRAY_SIZE);
    std::vector<XMFLOAT4> resultArray(ARRAY_SIZE);

    // Initialize
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        vec1Array[i] = { 1.0f + i * 0.0001f, 2.0f + i * 0.0001f, 3.0f + i * 0.0001f, 0.0f };
        vec2Array[i] = { 2.0f + i * 0.0001f, 3.0f + i * 0.0001f, 4.0f + i * 0.0001f, 0.0f };
    }

    // XMFLOAT4 approach (scalar cross product)
    auto start = high_resolution_clock::now();
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        XMFLOAT4 v1 = vec1Array[i];
        XMFLOAT4 v2 = vec2Array[i];
        // Cross product: (a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x)
        float x = v1.y * v2.z - v1.z * v2.y;
        float y = v1.z * v2.x - v1.x * v2.z;
        float z = v1.x * v2.y - v1.y * v2.x;
        resultArray[i] = { x, y, z, 0.0f };
    }
    auto end = high_resolution_clock::now();
    auto duration_float = duration_cast<milliseconds>(end - start);

    std::cout << "XMFLOAT4 cross product result sample: " << resultArray[0].x << ", " << resultArray[0].y << std::endl;
    std::cout << "XMFLOAT4 cross product time: " << duration_float.count() << " milliseconds" << std::endl;

    // XMVECTOR approach (SIMD cross product)
    start = high_resolution_clock::now();
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        XMVECTOR v1 = XMLoadFloat4(&vec1Array[i]);
        XMVECTOR v2 = XMLoadFloat4(&vec2Array[i]);
        XMVECTOR cross = XMVector3Cross(v1, v2);
        XMStoreFloat4(&resultArray[i], cross);
    }
    end = high_resolution_clock::now();
    auto duration_vector = duration_cast<milliseconds>(end - start);

    std::cout << "XMVECTOR cross product result sample: " << resultArray[0].x << ", " << resultArray[0].y << std::endl;
    std::cout << "XMVECTOR cross product time: " << duration_vector.count() << " milliseconds" << std::endl;
    std::cout << "Speedup: " << static_cast<double>(duration_float.count()) / duration_vector.count() << "x\n" << std::endl;
}

int main()
{
    std::cout << "=== XMVECTOR vs XMFLOAT4 Performance Benchmarks ===\n" << std::endl;

    std::cout << "--- Benchmark 1: Dot Product Chain ---" << std::endl;
    benchmarkDotProductChain();

    std::cout << "--- Benchmark 2: Quaternion Normalization ---" << std::endl;
    benchmarkQuaternionOps();

    std::cout << "--- Benchmark 3: Vector Normalize + Length ---" << std::endl;
    benchmarkNormalizeAndLength();

    std::cout << "--- Benchmark 4: Cross Product ---" << std::endl;
    benchmarkCrossProduct();

    return 0;
}
