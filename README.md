# LLM-Driven PCG

**건국대학교 컴퓨터공학부 졸업프로젝트 결과물**

대화 맥락에 반응하는 playable한 적응형 게임 환경 구축 프로젝트

2026학년도 졸업프로젝트 1팀

## 프로젝트 소개

플레이어와 NPC의 대화를 LLM으로 분석하고, 백엔드의 데이터 검증 및 보정 과정을 거쳐 Unreal Engine의 PCG를 활용하여 실제 플레이 가능한 게임 환경을 동적으로 생성하는 프로젝트입니다.

본 레포지토리는 Unreal Engine 클라이언트의 구현을 포함합니다.

## 주요 기능

- NPC 대화 인터페이스 및 백엔드 서버 연동
- JSON 기반 이동 경로 및 게임플레이 구역 생성
- 숲, 사막, 초원, 설원 테마별 환경 생성
- 적 AI, 전투, 회피, 위험 구역 및 재스폰 시스템
- 구역 클리어 및 로비 복귀 시스템

## 개발 환경

- Unreal Engine 5.6
- C++ / Blueprint / PCG
- Visual Studio 2022
- Git LFS

## 관련 레포지토리

- [LLM](https://github.com/kjs1214/LLMDrivenPlayablePCG-LLM)
- [Backend](https://github.com/ddaokki/LLM-Driven-PCG-Server)
