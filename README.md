# Top-K 탐색 알고리즘 성능 비교

## 1. 프로젝트 개요

전체 N개의 정수 중 가장 큰 K개의 원소를 찾는
Top-K 문제를 대상으로 세 알고리즘의 성능을 비교한다.

과제 1에서 구현한 병합 정렬과 힙 정렬의 개념을
활용하여 전체 정렬이 필요하지 않은 문제로 확장하였다.

## 2. 비교 알고리즘

| Algorithm | Time Complexity | Auxiliary Space |
|---|---|---|
| Full Sort (Merge Sort) | O(N log N) | O(N) |
| Min Heap | O(N log K), K >= 2 | O(K) |
| Quickselect | Expected O(N), Worst O(N^2) | O(1) |

세 알고리즘은 결과 내부의 정렬 순서와 관계없이
가장 큰 K개의 원소를 정확히 반환하는 것을 목표로 한다.

## 3. 실행 환경

- C17
- GCC
- GitHub Codespaces
- Python 3
- Matplotlib
- NumPy

## 4. 실행 방법

### 정확성 테스트

    make test

실험 결과: 51 checks, 0 failures

### 벤치마크 실행

    make run

### CSV 파일 생성

    ./src/main.out --csv > report/results.csv

### 그래프 생성

    python3 -m pip install -r requirements.txt
    make charts

### 빌드 파일 삭제

    make clean

## 5. 실험 조건

- N: 1,000 ~ 1,000,000
- K: 1 ~ 100,000
- 입력: 무작위, 오름차순, 내림차순, 중복 다수
- 난수 시드: 20261213
- 조건별 반복 측정: 5회
- 총 14개 실험 조건, 210회 알고리즘 실행
- 측정 항목: 실행 시간, 비교 횟수, 이동 횟수,
  추가 동적 메모리 사용량

입력 복사 및 결과 검증 시간은 측정에서 제외하였다.

## 6. 실험 결과

전체 측정값: [results.csv](report/results.csv)

### 데이터 크기에 따른 실행 시간

![N growth](report/growth-time.svg)

### K에 따른 실행 시간

![K growth](report/k-growth-time.svg)

### 입력 형태에 따른 실행 시간

![Input shapes](report/input-shapes-time.svg)

### 추가 메모리 사용량

![Memory](report/k-growth-memory.svg)

## 7. 결론

- K가 N에 비해 작을 때 Min Heap이 효율적이었다.
- 일부 중간 크기의 K에서는 Quickselect가 가장 빨랐다.
- 오름차순 입력에서는 병합 생략 최적화를 적용한
  Full Sort가 가장 빨랐다.
- Quickselect는 별도의 동적 보조 배열을 사용하지 않았다.
- 입력 특성과 K의 크기에 따라 적절한 알고리즘이 달라진다.

## 8. 실험의 한계

- 단일 실행 환경에서 측정하였다.
- 고정된 난수 시드를 사용하였다.
- 알고리즘 실행 순서를 무작위화하지 않았다.
- 실행 시간 측정 중 비교 및 이동 횟수도 집계하였다.
- 추가 메모리는 알고리즘의 동적 할당 공간만 측정하였다.

## 9. AI 활용 내역

ChatGPT를 활용하여 다음 작업을 진행하였다.

- 프로젝트 주제 선정 및 실험 설계
- Top-K 알고리즘의 원리와 복잡도 학습
- C 소스코드 및 테스트 코드 작성 지원
- 벤치마크 프로그램과 그래프 생성 코드 작성 지원
- 실제 측정 결과 분석 및 보고서 작성 지원

GitHub Codespaces에서 코드를 실행하여
정확성 테스트와 벤치마크 결과를 확인하였다.

## 10. 참고 자료

- https://en.wikipedia.org/wiki/Selection_algorithm
- https://en.wikipedia.org/wiki/Quickselect
- https://en.wikipedia.org/wiki/Binary_heap
- https://en.wikipedia.org/wiki/Merge_sort
