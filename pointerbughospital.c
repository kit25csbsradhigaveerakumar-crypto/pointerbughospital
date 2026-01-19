#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main(void)
{
    srand((unsigned)time(NULL));

    int level = 1;
    int totalScore = 0;
    char playAgain = 'y';

    while(playAgain=='y'||playAgain=='Y') {

        // Clear screen (modern method, works in most terminals)
        printf("\033[2J\033[H");

        // ====== Original Game Variables ======
        int n, position=0;
        int health=100;
        int scans=0, maxScans;
        int numBugs=3; // base number of bugs
        int remainingBugs;
        int score=0;
        char move;

        int *organs=NULL;

        // ==== Game Intro & Rules ====
        printf("\n=== POINTER BUG HOSPITAL Level %d ===\n\n", level);
        printf("RULES:\n");
        printf("1. Find and treat all bugs before health reaches 0.\n");
        printf("2. Moving left from first organ or right from last organ is not allowed.\n");
        printf("3. Each wrong scan decreases health by 10%%.\n");
        printf("4. Maximum scans allowed = number of organs + 2.\n");
        printf("5. Score: +10 for bug treated, -2 for wrong scan, -5 for hitting boundaries.\n\n");

        // ASCII Map Legend
        printf("ASCII Map Symbols:\n");
        printf("[D] = Doctor's current position\n");
        printf("[O] = Healthy organ\n");
        printf("[?] = Organ with a bug (infection)\n");
        printf("[X] = Bug treated, organ safe\n\n");

        // Ask user for number of organs
        do {
            printf("Enter number of organs in the patient (min 5, max 10 recommended): ");
            scanf("%d",&n);
            if(n<5) printf("Minimum 5 organs required. Try again.\n");
        } while(n<5);

        // Allocate memory
        organs = (int*)malloc(n*sizeof(int));
        if(!organs){ printf("Memory allocation failed.\n"); return 1; }
        for(int i=0;i<n;i++) organs[i]=0; // 0=healthy

        // Place bugs randomly (avoid first organ)
        remainingBugs=numBugs;
        for(int i=0;i<numBugs;i++){
            int bugPos;
            do{ bugPos = rand()%n; } while(organs[bugPos]==1 || bugPos==0);
            organs[bugPos]=1;
        }

        // Critical Bug (Heart/Brain)
        const char *organList[10]={"Stomach","Liver","Kidney","Heart","Lung","Brain","Intestine","Spleen","Pancreas","Bladder"};
        for(int i=0;i<n;i++){
            if(strcmp(organList[i%10],"Heart")==0 || strcmp(organList[i%10],"Brain")==0){
                organs[i]=2; // 2=critical bug
                remainingBugs++;
                break;
            }
        }

        maxScans = n+2;
        printf("\nDoctor starts at organ 0. Max scans: %d\n", maxScans);

        // Assign organ names
        char organNames[n][20];
        for(int i=0;i<n;i++) strcpy(organNames[i], organList[i%10]);

        // Organ facts
        const char *organFacts[10]={
            "Stomach: Breaks down food using acids and enzymes.",
            "Liver: Detoxifies blood and produces bile.",
            "Kidney: Filters waste from the blood to produce urine.",
            "Heart: Pumps blood throughout the body.",
            "Lung: Responsible for breathing and oxygen exchange.",
            "Brain: Controls body functions and processes information.",
            "Intestine: Absorbs nutrients from food.",
            "Spleen: Helps fight infection and recycles blood cells.",
            "Pancreas: Produces digestive enzymes and insulin.",
            "Bladder: Stores urine before excretion."
        };

        // Game Loop
        while(scans<maxScans && health>0 && remainingBugs>0){

            // ASCII map
            printf("\nOrgans: ");
            for(int i=0;i<n;i++){
                if(i==position) printf("[D]");
                else if(organs[i]==0) printf("[O]");
                else if(organs[i]==1 || organs[i]==2) printf("[?]");
                else printf("[X]");
            }

            printf("\nHealth: %d%%, Scans used: %d/%d, Remaining Bugs: %d, Score: %d\n",
                health, scans, maxScans, remainingBugs, score);

            // Random Event (20%)
            if(rand()%5==0){
                if(rand()%2==0){ health+=5; if(health>100) health=100; printf("Lucky! Health +5\n"); }
                else { health-=5; if(health<0) health=0; printf("Unexpected infection! Health -5\n"); }
            }

            printf("Move (l=left, r=right): ");
            scanf(" %c",&move);

            // Movement validation
            if(move=='l'||move=='L'){
                if(position>0) position--;
                else { printf("Boundary! Can't move left. Health -5, Score -5\n"); health-=5; score-=5; continue; }
            }
            else if(move=='r'||move=='R'){
                if(position<n-1) position++;
                else { printf("Boundary! Can't move right. Health -5, Score -5\n"); health-=5; score-=5; continue; }
            }
            else { printf("Invalid input! Use 'l' or 'r'. Health -2, Score -2\n"); health-=2; score-=2; continue; }

            scans++;
            int *doctorPtr = &organs[position];

            // Bug found
            if(*doctorPtr==1 || *doctorPtr==2){
                printf("\nBUG FOUND in %s! Treated successfully.\n", organNames[position]);
                remainingBugs--;
                if(*doctorPtr==2) score+=15; else score+=10;
                *doctorPtr=0;

                int idx=-1;
                for(int i=0;i<10;i++) if(strcmp(organNames[position],organList[i])==0){ idx=i; break;}
                if(idx!=-1) printf("Educational Fact: %s\n", organFacts[idx]);

                if(strcmp(organNames[position],"Heart")==0 || strcmp(organNames[position],"Brain")==0)
                    printf("Excellent! Bug treated in a critical organ!\n");
                else
                    printf("Good work! Early detection helps patient recover faster.\n");
            }
            else{
                health-=10;
                score-=2;

                int nearestBug=-1;
                for(int i=0;i<n;i++) if(organs[i]==1 || organs[i]==2){ nearestBug=i; break;}
                if(nearestBug!=-1){
                    if(position<nearestBug) printf("No bug here. Hint: Infection may be on the RIGHT side.\n");
                    else printf("No bug here. Hint: Infection may be on the LEFT side.\n");
                }
            }
        }

        // Game Over
        if(remainingBugs==0) printf("\nAll bugs treated! Patient saved successfully!\n");
        else{
            printf("\nTreatment failed.\nRemaining bugs were at positions: ");
            for(int i=0;i<n;i++) if(organs[i]==1 || organs[i]==2) printf("%d (%s) ", i, organNames[i]);
            printf("\nPatient condition critical.\n");
        }

        printf("Level Score: %d\n", score);
        totalScore+=score;
        free(organs);

        // Next level option
        level++;
        printf("Total Score so far: %d\n", totalScore);
        printf("Play next level? (y/n): ");
        scanf(" %c",&playAgain);
    }

    printf("\n=== GAME OVER ===\nFinal Score: %d\nThanks for playing!\n", totalScore);
    return 0;
}
