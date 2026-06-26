#include <iostream>
#include <cstdint>
#include <cstdio>
#include <vector>

// 32비트 네트워크 바이트 순서(빅 엔디안) -> 호스트 바이트 순서(리틀 엔디안) 변환 함수
uint32_t my_ntohl(uint32_t n) {
    return ((n & 0xFF000000) >> 24) |
           ((n & 0x00FF0000) >> 8)  |
           ((n & 0x0000FF00) << 8)  |
           ((n & 0x000000FF) << 24);
}

// 파일에서 4바이트 정수를 읽어오는 함수
bool read_uint32_from_file(const char* filename, uint32_t& out_value) {
    FILE* fp = fopen(filename, "rb"); // 바이너리 읽기 모드로 열기
    if (fp == nullptr) {
        std::cerr << "[에러] 파일을 열 수 없습니다: " << filename << std::endl;
        return false;
    }

    uint32_t buffer = 0;
    // 4바이트 크기만큼 1개 읽어옴
    size_t read_bytes = fread(&buffer, 1, sizeof(uint32_t), fp);
    fclose(fp);

    if (read_bytes < sizeof(uint32_t)) {
        std::cerr << "[에러] 파일 크기가 4바이트보다 작습니다: " << filename << std::endl;
        return false;
    }

    // 네트워크 바이트 순서(빅 엔디안)를 시스템 바이트 순서로 변환
    out_value = my_ntohl(buffer);
    return true;
}

int main(int argc, char* argv[]) {
    // 인자 개수 확인 (실행 파일 이름 외에 최소 1개 이상의 파일명이 필요)
    if (argc < 2) {
        std::cerr << "사용법(Syntax) : sum-nbo <file1> [<file2> <file3> ...]" << std::endl;
        return 1;
    }

    std::vector<uint32_t> numbers;
    uint32_t sum = 0;
    bool has_error = false;

    // 각 인자(파일명)순서대로 파일을 읽어 값을 리스트에 추가하고 합산
    for (int i = 1; i < argc; ++i) {
        uint32_t val = 0;
        if (!read_uint32_from_file(argv[i], val)) {
            has_error = true;
            break; // 에러 발생 시 진행 중단
        }
        numbers.push_back(val);
        sum += val; // Overflow는 무시하고 누적 합산
    }

    // 에러가 있었다면 프로그램을 종료
    if (has_error) {
        return 1;
    }

    // 요구사항 예시 포맷에 맞게 출력 처리
    // 예: 1000(0x000003e8) + 500(0x000001f4) + 200(0x000000c8) = 1700(0x000006a4)
    for (size_t i = 0; i < numbers.size(); ++i) {
        printf("%u(0x%08x)", numbers[i], numbers[i]);
        if (i < numbers.size() - 1) {
            printf(" + ");
        }
    }
    printf(" = %u(0x%08x)\n", sum, sum);

    return 0;
}
