#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//주사위 굴리기 함수
void rollDice(int dice[], int keep[]){
    for(int i=0;i<5;i++){
        if(!keep[i]){        //주위 고정
            dice[i]=(rand()%6)+1;
        }
    }
}

void SortDice(int dice[]){ //버블정렬
    int temp;   //바구니

    for(int i=0;i<4;i++){       //반복 횟수를 결정
        for(int j=0;j<4-i;j++){     //가장 큰 주사위를 뒤로, 4-i 즉 한바퀴 후에는 숫자 하나가 이미 자리를 잡아서 3바퀴만 돌리면 되니까
            if(dice[j]>dice[j+1]){  //dice[j]현재 내가 보고있는 주사위 [j+1]바로 오른쪽 주사위 / j가 0일 때는 dice[0]과 dice[1] 비교, j가 1이 되면 dice[1]과 dice[2] 비교
                temp=dice[j];
                dice[j]=dice[j+1];
                dice[j+1]=temp;
            }
        }
    }
}

// ---------------------------------------------------------
// 족보
// ---------------------------------------------------------

int Ones(int dice[]){
    int counts[7]={0};    //counts[1]은 1개 만큼 저장 즉 저장개수 // ={0}; 배열 선언시 배열의 모든 요소를 한꺼번에 0으로 초기화
    for(int i=0;i<5;i++){   //5번 반복
        counts[dice[i]]++;  //dice에서 받은 수가1이면 counts+1
    }
    return counts[1]*1;
}

int Twos(int dice[]){
    int counts[7]={0};
    for(int i=0;i<5;i++){
        counts[dice[i]]++;
    }
    return counts[2]*2;
}

int Threes(int dice[]){
    int counts[7]={0};
    for(int i=0;i<5;i++){
        counts[dice[i]]++;
    }
    return counts[3]*3;
}

int Fours(int dice[]){
    int counts[7]={0};
    for(int i=0;i<5;i++){
        counts[dice[i]]++;
    }
    return counts[4]*4;
}

int Fives(int dice[]){
    int counts[7]={0};
    for(int i=0;i<5;i++){
        counts[dice[i]]++;
    }
    return counts[5]*5;
}

int Sixes(int dice[]){
    int counts[7]={0};
    for(int i=0;i<5;i++){
        counts[dice[i]]++;
    }
    return counts[6]*6;
}

int Choice(int dice[]){ //choice는(주사위 총합)
    int sum=0;
    for (int i=0; i<5;i++){
        sum+=dice[i]; // 주사위 5개의 값을 모두 더함
    }
    return sum;
}

int FourOfAKind(int dice[]){
    int tempDice[5];
    for(int i=0; i<5; i++) tempDice[i] = dice[i];

    SortDice(tempDice); //정렬

    if(tempDice[0]==tempDice[3] || tempDice[1]==tempDice[4]){   //dice[0]==dice[3](앞의 4개가 같은 경우) dice[1]==dice[4](뒤의 4개가 같은 경우)
        int sum=0;
        for(int i=0;i<5;i++){
            sum+=tempDice[i];
        }
        return sum;     //(성공)포카인드가 맞다면 계산된 점수 표기후 종료
    }
    return 0;   //(실패)포카인드가 아니라면 족보 점수 0점 처리
}

int FullHouse(int dice[]){
    int tempDice[5];
    for(int i=0; i<5; i++) tempDice[i] = dice[i];

    SortDice(tempDice); //정렬

    if(tempDice[0]==tempDice[2]&&tempDice[3]==tempDice[4] ||tempDice[0]==tempDice[1]&&tempDice[2]==tempDice[4]){
        int sum=0;
        for(int i=0;i<5;i++){
            sum+=tempDice[i];
        }
        return sum;
    }
    return 0;
}

int SmallStraight(int dice[]){
    int tempDice[5];
    for(int i=0; i<5; i++) tempDice[i] = dice[i];

    SortDice(tempDice); //정렬

    int counts=1;

    for(int i=0;i<4;i++){   //앞 뒤 칸을 비교하기 때문에 4번만/(0번-1번)(1번-2번)(2번-3번)(3번-4번)
        if(tempDice[i]<tempDice[i+1]){
            if(tempDice[i+1]==tempDice[i]+1){   // 정확히 1 차이가 난다면
                counts++;      //연속 횟수 카운트
            }else{  //숫자가 커지긴 하는데 1 차이가 아니라면
                if(counts<4) counts=1;  //연속 횟수가 4보다 작다면 초기화
            }
        }
        if(counts>=4)return 15;
    }
    return 0;
}

int LargeStraight(int dice[]){
    int tempDice[5];
    for(int i=0; i<5; i++) tempDice[i] = dice[i];
    SortDice(tempDice);

    int counts=1;
    for(int i=0;i<4;i++){
        if(tempDice[i]<tempDice[i+1]){
            if(tempDice[i+1]==tempDice[i]+1){
                counts++;
            }else{
                if(counts<5) counts=1;
            }
        }
        if(counts>=5)return 30;
    }
    return 0;
}

int Yacht(int dice[]){
    int tempDice[5];
    for(int i=0; i<5; i++) tempDice[i]=dice[i];
    SortDice(tempDice); //정렬

    if(tempDice[0]!=0 && tempDice[0] == tempDice[4]){
       return 50;   //50점 고정이라 sum및 기타 코드 필요X
    }
    return 0;
}

// ---------------------------------------------------------
// 메인 로직
// ---------------------------------------------------------

int main() {
    srand(time(NULL));
    int dice[5] = {0};       // 주사위 5개의 값을 저장
    int keep[5] = {0};       // 어떤 주사위를 고정할지 저장 (1: 고정, 0: 리롤)
    int isUsed[13] = {0};    // 1~12번 족보 중 어떤 걸 썼는지 저장
    int action = 0;          // 1: 확정할지, 0: 다시 굴릴지 선택값
    int choice = 0;          // 몇 번 족보에 넣을지 선택한 번호
    int totalScore = 0;      // 게임 전체 누적 점수
    // --------------------------------------------------

    // 이후에 제가 드린 전체 라운드 반복문(for r = 1 to 12)이 이어지면 됩니다.

    // [추가] 전체 12개 족보를 다 채울 때까지 12번 반복합니다.
    for (int r = 1; r <= 12; r++) {
        int keep[5] = {0}; // 라운드 시작할 때마다 잠금 초기화
        int choice = 0;
        int action = 0;

        printf("\n============================\n");
        printf("    ROUND %d / 12 (현재 총점: %d)\n", r, totalScore);
        printf("============================\n");

        // --- 주사위 굴리기 로직 (기존 코드) ---
        for (int k = 0; k < 4; k++) {
            printf("\n[%d회차] 주사위를 굴립니다!\n", k + 1);
            rollDice(dice, keep);

            printf("결과: ");
            for (int i = 0; i < 5; i++) printf("[%d] ", dice[i]);
            printf("\n");

            // 점수 미리보기
            printf("\n[ 점수 미리보기 ]\n");
            printf("1.Ones:%d  2.Twos:%d  3.Threes:%d  4.Fours:%d  5.Fives:%d  6.Sixes:%d\n",
                    Ones(dice), Twos(dice), Threes(dice), Fours(dice), Fives(dice), Sixes(dice));
            printf("7.Choice:%d  8.4ofKind:%d  9.FullHouse:%d  10.S.Str:%d  11.L.Str:%d  12.Yacht:%d\n",
                    Choice(dice), FourOfAKind(dice), FullHouse(dice), SmallStraight(dice), LargeStraight(dice), Yacht(dice));

            if (k < 3) { // 1, 2회차일 때만 물어봄
                printf("\n지금 점수로 확정하시겠습니까? (1:확정, 0:다시 굴리기): ");
                scanf("%c", &action);
                while (getchar() != '\n'); // 입력 버퍼 청소 (실수 방지)

                if (action == 1) {
                    // 점수 확정을 선택한 경우 바로 족보 선택으로 이동
                    break;
                }

                // 다시 굴리기를 선택한 경우 잠금 설정
                printf("잠글 주사위 선택 (1:고정, 0:리롤) 5개 입력: ");
                for (int i = 0; i < 5; i++) {
                    scanf("%d", &keep[i]);
                }
                while (getchar() != '\n'); // 주사위 고정 입력 후 버퍼 청소
            } else {
                // 마지막 3회차일 때는 자동으로 루프 종료 후 아래 족보 선택으로 이동
                printf("\n마지막 기회가 끝났습니다.\n");
            }
        }

        // --- 족보 선택 및 중복 체크 (라운드당 1번 무조건 실행) ---
        while (1) {
            printf("확정할 족보 번호를 입력하세요 (1~12): ");
            if (scanf("%d", &choice) != 1) {
                while (getchar() != '\n');
                printf("숫자만 입력해주세요!\n");
                continue;
            }
            while (getchar() != '\n'); // 족보 번호 입력 후 버퍼 청소

            if (choice >= 1 && choice <= 12) {
                if (isUsed[choice] == 0) {
                    isUsed[choice] = 1; // 사용 완료 표시
                    break; // 올바른 선택이므로 while 루프 탈출
                } else {
                    printf("이미 사용했거나 잘못된 번호입니다. 다시 입력하세요.\n");
                }
            } else {
                printf("1번부터 12번 사이의 번호를 입력해주세요.\n");
            }
        }

        // --- 점수 계산 및 누적 (기존 switch-case 활용) ---
        int roundScore = 0;
        switch(choice) {
            case 1: roundScore = Ones(dice); break;
            case 2: roundScore = Twos(dice); break;
            case 3: roundScore = Threes(dice); break;
            case 4: roundScore = Fours(dice); break;
            case 5: roundScore = Fives(dice); break;
            case 6: roundScore = Sixes(dice); break;
            case 7: roundScore = Choice(dice); break;
            case 8: roundScore = FourOfAKind(dice); break;
            case 9: roundScore = FullHouse(dice); break;
            case 10: roundScore = SmallStraight(dice); break;
            case 11: roundScore = LargeStraight(dice); break;
            case 12: roundScore = Yacht(dice); break;
        }

        totalScore += roundScore;
        printf("\n>> %d번 항목에 %d점 확정! (누적 점수: %d)\n", choice, roundScore, totalScore);
    }

    printf("\n==========================================\n");
    printf("   GAME OVER! 최종 점수는 %d점입니다.\n", totalScore);
    printf("==========================================\n");

    return 0;
}
