#include "ui.hpp"
#include <iostream>
#include <mutex>

namespace {
std::mutex& print_mutex_storage() {
    static std::mutex print_mutex;
    return print_mutex;
}
}

std::mutex& C2UI::get_print_mutex() {
    return print_mutex_storage();
}

void C2UI::print_logo() {
    std::cout << "\033[1;36m"
              << "====================================================================\n"
              << "   _  ____   ___   _  _______   ___ ____    ____  _____ _____ \n"
              << "  / |/ / /  / _ | / |/ / ___/  / __/ __ \\  / __ \\/ ___// ___/ \n"
              << " /    / /__/ __ |/    / (_ /  / _// /_/ / / /_/ / /__ / /__   \n"
              << "/_/|_/____/_/ |_/_/|_/\\___/  /___/\\____/  \\____/\\___/ \\___/   \n"
              << "====================================================================\033[0m\n";
}

void C2UI::render_dashboard(const std::vector<AgentSession>& sessions) {
    std::lock_guard<std::mutex> lock(get_print_mutex());
    std::cout << "\n\033[1;33m[ 에이전트 접속 목록 ]\033[0m\n";
    std::cout << "--------------------------------------------------------------------\n";
    std::cout << " ID    IP              HOST            USER            OS          STATUS\n";
    std::cout << "--------------------------------------------------------------------\n";

    if (sessions.empty()) {
        std::cout << " (현재 연결된 에이전트가 없습니다.)\n";
    } else {
        int idx = 1;
        for (const auto& session : sessions) {
            std::cout << " [" << idx++ << "]   "
                      << session.ip << "\t"
                      << (session.hostname.empty() ? "-" : session.hostname) << "\t"
                      << (session.username.empty() ? "-" : session.username) << "\t"
                      << (session.os.empty() ? "-" : session.os) << "\t"
                      << (session.is_alive ? "\033[1;32mACTIVE\033[0m" : "\033[1;31mDEAD\033[0m") << "\n";
        }
    }
    std::cout << "--------------------------------------------------------------------\n\n";
}

void C2UI::show_lobby_help() {
    std::lock_guard<std::mutex> lock(get_print_mutex());
    std::cout << "\n\033[1;33m[ 메인 명령어 안내 ]\033[0m\n"
              << "  help                                     : 명령어 사용법 출력\n"
              << "  sessions                                 : 접속된 에이전트 목록 표시\n"
              << "  <ID 번호> 또는 sessions -i <ID>         : 해당 에이전트 제어 세션 진입 (예 : 1)\n"
              << "  build -p <payload> LHOST=<IP> LPORT=<PORT> -f <format> > <out>\n"
              << "                                           : 실행 바이너리 생성\n"
              << "  exit                                     : C2 서버 종료\n\n";
}

void C2UI::show_session_help() {
    std::lock_guard<std::mutex> lock(get_print_mutex());
    std::cout << "\n\033[1;33m[ 세션 전용 명령어 안내 ]\033[0m\n"
              << "  help                      : 도움말 출력\n"
              << "  back                      : 메인 로비로 복귀\n"
              << "  shell <command>           : 원격 쉘 명령 실행\n"
              << "  persist                   : 자동 실행(지속성) 설정\n"
              << "  selfdelete                : 에이전트 자기 삭제 시도 (Windows 전용)\n"
              << "  remove                    : 에이전트 목록에서 완전히 제거하고 로컬 로그 정리\n"
              << "  injectdll <proc> <dll>    : 프로세스에 DLL 삽입 (Windows 전용)\n"
              << "  upload <local> <remote>   : 에이전트로 파일 전달\n"
              << "  download <remote> <local> : 에이전트 파일 다운로드\n"
              << "  screenshot                : 타겟 화면 캡처 가져오기\n\n"
              << "  keylog_start              : 키로거 수집 시작\n"
              << "  keylog_stop               : 키로거 수집 중단\n"
              << "  keylog_view               : 수집된 로그 출력 및 txt 저장\n\n";
}