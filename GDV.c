//-------------------------------------------------------------------------------------------------
#include <getopt.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <ctype.h>
#include <assert.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/resource.h>

#include "DataTypes.h"
#include "Utilities.h"
#include "FileUtilities.h"
#include "Tokenizer.h"
#include "Parsing.h"
#include "Signature.h"
#include "Examine.h"
#include "List.h"
#include "ListStatistics.h"
#include "Tree.h"
#include "Compare.h"
#include "Modify.h"
#include "Interpret.h"
#include "PrintTSTP.h"
#include "SystemOnTPTP.h"

#include "GDV.h"
#include "LambdaPi.h"
#include "Dedukti.h"
//-------------------------------------------------------------------------------------------------
void GlobalInterruptHandler(int TheSignal) {

    extern int GlobalInterrupted;

    printf("GDV has been interrupted\n");
    GlobalInterrupted = 1;
}
//-------------------------------------------------------------------------------------------------
char * YesNo(int Boolean) {
    
    return(Boolean ? "yes" : "no");
}
//-------------------------------------------------------------------------------------------------
char * GenerateHelpLine(OptionsType Options,char Option,char * HelpLine) {

    strcpy(HelpLine,"No help for you!");
    switch(Option) {
        case 'q':
            sprintf(HelpLine,"    Quietness 0-4                 [%d]",Options.Quietness);
            break;
        case 'a':
            sprintf(HelpLine,"    Configure automatically       [%s]",YesNo(Options.AutoMode));
            break;
        case 'f':
            sprintf(HelpLine,"    Continue on failure           [%s]",YesNo(Options.ForceContinue));
            break;
        case 'x':
            sprintf(HelpLine,"    No expensive checks           [%s]",
YesNo(Options.NoExpensiveChecks));
            break;
        case 't':
            sprintf(HelpLine,"    Time limit per check          [%ds]",Options.TimeLimit);
            break;
        case 'k':
            sprintf(HelpLine,"    Keep files directory          [%s]",
Options.KeepFiles ? Options.KeepFilesDirectory : "None");
            break;
        case 'V': 
            sprintf(HelpLine,"    Print verified derivation     [%s]",
YesNo(Options.PrintVerifiedDerivation));
            break;
        case 'p':
            sprintf(HelpLine,"    Problem file                  [%s]",
strlen(Options.ProblemFileName) > 0 ? Options.ProblemFileName : "None");
            break;
        case 'e': 
            sprintf(HelpLine,"    A derivation extract          [%s]",
YesNo(Options.DerivationExtract));
            break;
        case 'l': 
            sprintf(HelpLine,"    (Don't) Verify leaves         [%s]",YesNo(Options.VerifyLeaves));
            break;
        case 'u': 
            sprintf(HelpLine,"    (Don't) Verify user semantics [%s]",
YesNo(Options.VerifyUserSemantics));
            break;
        case 'd': 
            sprintf(HelpLine,"    (Don't) Verify DAG inferences [%s]",
YesNo(Options.VerifyDAGInferences));
            break;
        case 'c': 
            sprintf(HelpLine,"    Converses 0=no,1=trust,2=yes  [%s]",
Options.CheckConverses == 0 ? "no" : Options.CheckConverses == 1 ? "trust original solver" :
"use converse solver");
            break;
        case 'v': 
            sprintf(HelpLine,"    Check parents SAT             [%s]",
YesNo(Options.CheckParentRelevance));
            break;
        case 'r': 
            sprintf(HelpLine,"    (Don't) Check refutation      [%s]",
YesNo(Options.CheckRefutation));
            break;
        case 'y': 
            sprintf(HelpLine,"    Unacc'y 0=none,1=proof,2=lax  [%s]",
Options.Unacceptability == 0 ? "none" : Options.Unacceptability == 1 ? "proof" : "lax");
            break;
        case 'g': 
            sprintf(HelpLine,"    Only generate obligations     [%s]",
YesNo(Options.GenerateObligations));
            break;
        case 'n': 
            sprintf(HelpLine,"    Generate definitions          [%s]",
YesNo(Options.GenerateDefinitions));
            break;
        case 's': 
            sprintf(HelpLine,"    (Don't) Generate ASked        [%s]",
YesNo(Options.GenerateSkolemizations));
            break;
        case 'o': 
            sprintf(HelpLine,"    Generate epsilon terms        [%s]",
YesNo(Options.GenerateEpsilonTerms));
            break;
        case 'L': 
            sprintf(HelpLine,"    LambdaPi files' root path     [%s]",
Options.GenerateLambdaPiFiles ? Options.RootPath : "None - files not generated");
            break;
        case 'M': 
            sprintf(HelpLine,"    Check with lambdapi           [%s]",YesNo(Options.CallLambdaPi));
            break;
        case 'D': 
            sprintf(HelpLine,"    Dedukti files' root path      [%s]",
Options.GenerateDeduktiFiles ? Options.RootPath : "None - files not generated");
            break;
        case 'K': 
            sprintf(HelpLine,"    Check with dedukti            [%s]",YesNo(Options.CallDedukti));
            break;
        case 'T': 
            sprintf(HelpLine,"    Use local SystemOnTPTP        [%s]",YesNo(Options.UseLocalSoT));
            break;
        case 'P': 
            sprintf(HelpLine,"    THM prover                    [%s]",Options.THMProver);
            break;
        case 'U': 
            sprintf(HelpLine,"    UNS checker                   [%s]",Options.UNSChecker);
            break;
        case 'C': 
            sprintf(HelpLine,"    CSA prover                    [%s]",Options.CSAProver);
            break;
        case 'S': 
            sprintf(HelpLine,"    SAT checker                   [%s]",Options.SATChecker);
            break;
        case 'z': 
            sprintf(HelpLine,"    Print ze setup                [%s]",YesNo(Options.PrintSetup));
            break;
        case 'Z': 
            sprintf(HelpLine,"    Print ze setup and exit       [%s]",
YesNo(Options.PrintSetup == 2));
            break;
        case 'h':
        case '?':
            sprintf(HelpLine,"    Display this help");
            break;
        default:
            break;
    }

    return(HelpLine);
}
//-------------------------------------------------------------------------------------------------
void PrintOptions(OptionsType Options) {

    extern struct option LongOptions[];
    int OptionIndex;
    String HelpLine;

    printf("\nOptions are ...\n");
    OptionIndex = 0;
    while (LongOptions[OptionIndex].val != 0) {
//----Print the group headings
        switch (LongOptions[OptionIndex].val) {
            case 'q':
                printf("---- Options for processing\n");
                break;
            case 'e':
                printf("---- Options controlling what to do\n");
                break;
            case 'P':
                printf("---- Options for running ATP systems and tools\n");
                break;
            case 'z':
                printf("---- Options that provide information\n");
                break;
            default:
                break;
        }
//----Print the option and its help
        printf("  -%c --%-25s",LongOptions[OptionIndex].val,LongOptions[OptionIndex].name);
        printf("    %s\n",GenerateHelpLine(Options,LongOptions[OptionIndex].val,HelpLine));
        OptionIndex++;
    }
    if (strlen(Options.DerivationFileName) > 0) {
        printf("The derivation file is ...\n  %s\n",Options.DerivationFileName);
    }
}
//--------------------------------------------------------------------------------------------------
OptionsType InitializeOptions() {

    OptionsType Options;

//----Options for processing
    Options.Quietness = 1;
    Options.AutoMode = 0;
    Options.ForceContinue = 0;
    Options.NoExpensiveChecks = 0;
    Options.TimeLimit = DEFAULT_TIME_LIMIT;
    Options.KeepFiles = 0;
    strcpy(Options.KeepFilesDirectory,DEFAULT_KEEP_FILES_DIRECTORY);
    strcpy(Options.ProblemFileName,"");
    strcpy(Options.DerivationFileName,"--");
//----What to do
    Options.DerivationExtract = 0;
    Options.VerifyLeaves = 1;
    Options.VerifyUserSemantics = 1;
    Options.VerifyDAGInferences = 1;
    Options.CheckConverses = 1;
    Options.CheckParentRelevance = 0;
    Options.CheckRefutation = 1;
    Options.Unacceptability = 0;
    Options.GenerateObligations = 0;
    Options.GenerateDefinitions = 0;
    Options.GenerateSkolemizations = 1;
    Options.GenerateEpsilonTerms = 0;
    Options.GenerateLambdaPiFiles = 0;
    Options.CallLambdaPi = 0;
    Options.GenerateDeduktiFiles = 0;
    Options.CallDedukti = 0;
    strcpy(Options.RootPath,"");
    Options.UseLocalSoT = 0;
    Options.PrintVerifiedDerivation = 0;
    Options.ProofType = NONE;
//----ATP systems
    strcpy(Options.THMProver,"");
    strcpy(Options.UNSChecker,"");
    strcpy(Options.CSAProver,"");
    strcpy(Options.SATChecker,"");
//----User information
    Options.PrintSetup = 0;

    return(Options);
}
//--------------------------------------------------------------------------------------------------
//----Process options and fills out the struct with user's command line arguments
OptionsType ProcessCommandLine(OptionsType Options,int argc,char * argv[]) {

    extern struct option LongOptions[];
    extern int GlobalAbnormalExit;
    int OptionChar;
    int OptionStartIndex;

    OptionStartIndex = 0;
    while ((OptionChar = getopt_long(argc,argv,"+q:afxt:k:Vp:eludc:vry:gnsoD:KL:MTP:U:C:S:zZh",
LongOptions,&OptionStartIndex)) != -1) {
        switch (OptionChar) {
//----Options for processing
            case 'q': Options.Quietness = atoi(optarg); break;
            case 'a': Options.AutoMode = 1; break;
            case 'f': Options.ForceContinue = 1; break;
            case 'x': Options.NoExpensiveChecks = 1; break;
            case 't': Options.TimeLimit = atoi(optarg); break;
            case 'k':
                Options.KeepFiles = 1;
                strcpy(Options.KeepFilesDirectory,optarg);
                break;
            case 'V': Options.PrintVerifiedDerivation = 1; break;
            case 'p': strcpy(Options.ProblemFileName,optarg); break;
//----What to do
            case 'e': Options.DerivationExtract = 1; 
                      Options.CheckRefutation = 0;
                      break;
            case 'l': Options.VerifyLeaves = 0; break;
            case 'u': Options.VerifyUserSemantics = 0; break;
            case 'd': Options.VerifyDAGInferences = 0; break;
            case 'c': Options.CheckConverses = atoi(optarg); break;
            case 'v': Options.CheckParentRelevance = 1; break;
            case 'r': Options.CheckRefutation = 0; 
                      break;
            case 'y': Options.Unacceptability = atoi(optarg); break;
            case 'g': Options.GenerateObligations = 1; break;
            case 'n': Options.GenerateDefinitions = 1; break;
            case 's': Options.GenerateSkolemizations = 0; Options.GenerateEpsilonTerms = 0; break;
            case 'o': Options.GenerateEpsilonTerms = 1; Options.GenerateSkolemizations = 0; break;
            case 'L': //----Requires k
                Options.GenerateDeduktiFiles = 0;
                Options.GenerateLambdaPiFiles = 1;
                strcpy(Options.RootPath,optarg);
//----Set to a LambdaPi prover unless user has specified on
                if (!strcmp(Options.THMProver,"")) {
                    strcpy(Options.THMProver,DEFAULT_LAMBDAPI_PROVER);
                }
                break;
            case 'M': //----Requires L, which requires k
                Options.CallDedukti = 0;
                Options.CallLambdaPi = 1; 
                break;
            case 'D': //----Requires k
                Options.GenerateDeduktiFiles = 1;
                Options.GenerateLambdaPiFiles = 0;
                strcpy(Options.RootPath,optarg);
                if (!strcmp(Options.THMProver,"")) {
                    strcpy(Options.THMProver,DEFAULT_DEDUKTI_PROVER);
                }
                break;
            case 'K': //----Requires D, which requires k
                Options.CallDedukti = 1; 
                Options.CallLambdaPi = 0;
                break;
            case 'T': Options.UseLocalSoT = 1; break;
//----ATP systems to be used
            case 'P': strcpy(Options.THMProver,optarg); break;
            case 'U': strcpy(Options.UNSChecker,optarg); break;
            case 'C': strcpy(Options.CSAProver,optarg); break;
            case 'S': strcpy(Options.SATChecker,optarg); break;
//----Information
            case 'z': Options.PrintSetup = 1; break;
            case 'Z': Options.PrintSetup = 2; break;
            case 'h':
            case '?':
                printf("Usage: %s <options> <derivation file>\n",argv[0]);
                PrintOptions(Options);
                GlobalAbnormalExit = 0;
                exit(EXIT_SUCCESS);
                break;
            default:
                printf("  ERROR: Something wrong in option processing\n");
                printf("Usage: %s <options> <derivation file>\n",argv[0]);
                printf("<options> for processing are ...\n");
                PrintOptions(Options);
                GlobalAbnormalExit = 0;
                exit(EXIT_FAILURE);
                break;
        }
    }

//----The program to control must be next
    if (optind < argc) {
        strcpy(Options.DerivationFileName,argv[optind]);
    }
    if (strlen(Options.DerivationFileName) == 0) {
        printf("  ERROR: No derivation file provided\n");
        exit(EXIT_FAILURE);
    }

    if ((Options.GenerateLambdaPiFiles || Options.GenerateDeduktiFiles) && 
Options.GenerateObligations) {
        printf(
"  ERROR:   To generate LambdaPi (-L), or Dedukti (-K) files, generate obligations (-g) must be off\n");
        exit(EXIT_FAILURE);
    }
//----CallLambdaPi requires GenerateLambdaPiFiles, CallDedukti requires GenerateDeduktiFiles
    if (Options.CallLambdaPi && !Options.GenerateLambdaPiFiles) {
        printf(
"  ERROR:   To call LambdaPi (-M) you need to generate LambdaPi files (-L)\n");
        exit(EXIT_FAILURE);
    }

    if (Options.CallDedukti && !Options.GenerateDeduktiFiles) {
        printf(
"  ERROR:   To call Dedukti (-K) you need to generate Dedukti files (-D)\n");
        exit(EXIT_FAILURE);
    }
//----GenerateLambdaPiFiles and GenerateObligations require a KeepFilesDirectory
    if ((Options.GenerateLambdaPiFiles || Options.GenerateDeduktiFiles || 
Options.GenerateObligations) && !Options.KeepFiles) {
        printf(
"  ERROR:   To generate obligations (-g) or LambdaPi files (-L), you need to keep files (-k)\n");
        exit(EXIT_FAILURE);
    }
//----If only generating obligations turn off systems with time limit of 0
    if (Options.GenerateObligations) {
        Options.TimeLimit = 0;
    }

//----Echo if in verbose mode
    if (Options.Quietness == 0) {
        PrintOptions(Options);
    }

    return(Options);
}
//-------------------------------------------------------------------------------------------------
//----Why won't gcc let me make this static?
struct option LongOptions[] = {
    {"quietness",               required_argument, NULL, 'q'},
    {"auto-mode",               no_argument,       NULL, 'a'},
    {"force-continue",          no_argument,       NULL, 'f'},
    {"no-expensive-checks",     no_argument,       NULL, 'x'},
    {"time-limit",              required_argument, NULL, 't'},
    {"keep-files-directory",    required_argument, NULL, 'k'},
    {"print-verified",          no_argument,       NULL, 'V'},
    {"problem-file",            required_argument, NULL, 'p'},
    {"derivation-extract",      no_argument,       NULL, 'e'},
    {"verify-leaves",           no_argument,       NULL, 'l'},
    {"verify-user-semantics",   no_argument,       NULL, 'u'},
    {"verify-dag-inferences",   no_argument,       NULL, 'd'},
    {"check-converse",          required_argument, NULL, 'c'},
    {"check-parent-relevance",  no_argument,       NULL, 'v'},
    {"check-refutation",        no_argument,       NULL, 'r'},
    {"generate-obligations",    no_argument,       NULL, 'g'},
    {"generate-definitions",    no_argument,       NULL, 'n'},
    {"generate-skolemizations", no_argument,       NULL, 's'},
    {"generate-epsilon-terms",  no_argument,       NULL, 'o'},
    {"generate-lambdapi-files", required_argument, NULL, 'L'},
    {"call-lambdapi",           no_argument,       NULL, 'M'},
    {"generate-dedukti-files",  required_argument, NULL, 'D'},
    {"call-dedukti",            no_argument,       NULL, 'K'},
    {"use-local-systems",       no_argument,       NULL, 'T'},
    {"thm-prover",              required_argument, NULL, 'P'},
    {"uns-checker",             required_argument, NULL, 'U'},
    {"csa-prover",              required_argument, NULL, 'C'},
    {"sat-checker",             required_argument, NULL, 'S'},
    {"print-setup",             no_argument,       NULL, 'z'},
    {"print-setup-and-exit",    no_argument,       NULL, 'Z'},
    {"help",                    no_argument,       NULL, 'h'},
    {NULL,0,NULL,0}
};
//--------------------------------------------------------------------------------------------------
void EmptyAndDeleteDirectory(char * Directory) {

    String UNIXCommand;

    if (Directory != NULL) {
        sprintf(UNIXCommand,"rm -rf %s",Directory);
        RunSystemCommand(UNIXCommand);
    }
}
//-------------------------------------------------------------------------------------------------
int CreateKeepFilesDirectory(String KeepFilesDirectory,String DerivationFileName) {

    String DerivationFileBasename;
    String Command;

    if (!strcmp(DerivationFileName,"--")) {
        sprintf(DerivationFileBasename,"GDV%06d",getpid());
    } else {
        PathBasename(DerivationFileName,DerivationFileBasename,NULL);
    }

    strcat(KeepFilesDirectory,"/");
    strcat(KeepFilesDirectory,DerivationFileBasename);
    strcat(KeepFilesDirectory,".gdv");

//----Delete any previous version
    EmptyAndDeleteDirectory(KeepFilesDirectory);
//----And make the new one
//----Hack because I need -p    if (mkdir(KeepFilesDirectory,0755) != 0) {
    sprintf(Command,"mkdir -p %s",KeepFilesDirectory);
    RunSystemCommand(Command);
    return(1);
}
//-------------------------------------------------------------------------------------------------
int PassesBNFParser(OptionsType Options,char * FileName) {

    char FilesDirectoryTemplate[] = "/tmp/BNFParser-XXXXXX";
    char * FilesDirectory;
    String SystemResult;
    SZSResultType SZSResult;
    String OutputFileName;
    int Result;
    String Command;

    if ((FilesDirectory = mkdtemp(FilesDirectoryTemplate)) == NULL) {
        QPRINTF(Options,4)("  ERROR: Cannot make a temporary directory for BNFParser\n");
        exit(EXIT_FAILURE);
    }

    if (SystemOnTPTPGetResult(1,FileName,BNFPARSER,Options.TimeLimit,""," ","",1,FilesDirectory,
"BNFParserOutput.txt",OutputFileName,SystemResult,NULL,Options.UseLocalSoT)) {
        SZSResult = StringToSZSResult(SystemResult);
        if (SZSResult != SUC) {
            printf(" OUTPUT:\n");fflush(stdout);
            strcpy(Command,"sed -e '1,/START OF SYSTEM OUTPUT/d' -e '/END OF SYSTEM OUTPUT/,$d' ");
            strcat(Command,OutputFileName);
            RunSystemCommand(Command);
            Result = 0;
        } else {
            Result = 1;
        }
    } else {
        Result = 0;
    }
    EmptyAndDeleteDirectory(FilesDirectory);
    return(Result);
}
//-------------------------------------------------------------------------------------------------
double GetTotalCPUTime(void) {

    struct rusage MyTime;
    struct rusage ChildTime;

    if (getrusage(RUSAGE_SELF,&MyTime) == 0 && getrusage(RUSAGE_CHILDREN,&ChildTime) == 0) {
        return(
MyTime.ru_utime.tv_sec + MyTime.ru_utime.tv_usec/1000000.0 + 
ChildTime.ru_utime.tv_sec + ChildTime.ru_utime.tv_usec/1000000.0 +
MyTime.ru_stime.tv_sec + MyTime.ru_stime.tv_usec/1000000.0 + 
ChildTime.ru_stime.tv_sec + ChildTime.ru_stime.tv_usec/1000000.0
);
    } else {
        return(-1.0);
    }
}
//-------------------------------------------------------------------------------------------------
char * MakePrintableList(StringParts Names,int NumberOfNames,char * ListNames) {

    int NameNumber;
    char * Buffer;
    int BufferSize;

//----Build in malloced memory
    MakeBuffer(&Buffer,&BufferSize);

    for (NameNumber = 0;NameNumber < NumberOfNames;NameNumber++) {
        ExtendString(&Buffer,Names[NameNumber],&BufferSize);
//----No space after last one
        if (NameNumber < NumberOfNames-1) {
            ExtendString(&Buffer," ",&BufferSize);
        }
    }

    return(BufferReturn(&Buffer,ListNames));
}
//-------------------------------------------------------------------------------------------------
char * MakePrintableListFromList(LISTNODE Head,char * ListNames) {

    char * Buffer;
    int BufferSize;
    String OneName;

//----Build in malloced memory
    MakeBuffer(&Buffer,&BufferSize);

    while (Head != NULL) {
        ExtendString(&Buffer,GetName(Head->AnnotatedFormula,OneName),&BufferSize);
        ExtendString(&Buffer," ",&BufferSize);
        Head = Head->Next;
    }

    return(BufferReturn(&Buffer,ListNames));
}
//-------------------------------------------------------------------------------------------------
int IsNewPredicate(char * Symbol,SIGNATURE Signature) {

    SYMBOLNODE SymbolInSignature;

    SymbolInSignature = IsSymbolInSignatureList(Signature->Predicates,Symbol,-1,NULL);
    return(SymbolInSignature != NULL && GetSignatureUses(SymbolInSignature) == 1 &&
IsSymbolInSignatureList(Signature->Functions,Symbol,-1,NULL) == NULL &&
IsSymbolInSignatureList(Signature->Types,Symbol,-1,NULL) == NULL);
}
//-------------------------------------------------------------------------------------------------
int IsNewFunction(char * Symbol,SIGNATURE Signature) {

    SYMBOLNODE SymbolInSignature;

    return((SymbolInSignature = IsSymbolInSignatureList(Signature->Functions,Symbol,-1,NULL)) !=
NULL && GetSignatureArity(SymbolInSignature) == 1 &&
IsSymbolInSignatureList(Signature->Predicates,Symbol,-1,NULL) == NULL &&
IsSymbolInSignatureList(Signature->Types,Symbol,-1,NULL) == NULL);
}
//-------------------------------------------------------------------------------------------------
int IsNewType(char * Symbol,SIGNATURE Signature) {

    SYMBOLNODE SymbolInSignature;

    return((SymbolInSignature = IsSymbolInSignatureList(Signature->Types,Symbol,-1,NULL)) !=
NULL && GetSignatureArity(SymbolInSignature) == 1 &&
IsSymbolInSignatureList(Signature->Predicates,Symbol,-1,NULL) == NULL &&
IsSymbolInSignatureList(Signature->Functions,Symbol,-1,NULL) == NULL);
}
//-------------------------------------------------------------------------------------------------
// #define MAX_INTRODUCED_SYMBOLS 1024
// int IsNewlyIntroducedSymbol(char * Symbol) {
// 
//     static int NumberOfSymbols = 0;
//     static String IntroducedSymbols[MAX_INTRODUCED_SYMBOLS];
//     int Index;
// 
//     for (Index = 0; Index < NumberOfSymbols; Index++) {
//         if (!strcmp(Symbol,IntroducedSymbols[Index])) {
//             return(0);
//         }
//     }
//     if (NumberOfSymbols < MAX_INTRODUCED_SYMBOLS) {
//         strcpy(IntroducedSymbols[NumberOfSymbols++],Symbol);
//         return(1);
//     } else {
//         printf("  ERROR: Out of space for storing introduced symbols\n");
//         exit(EXIT_FAILURE);
//     }
// }
//-------------------------------------------------------------------------------------------------
void AddVerifiedTag(ANNOTATEDFORMULA AnnotatedFormula,SIGNATURE Signature,char * TagValue) {

    String VerifiedTag;

    sprintf(VerifiedTag,"verified(%s)",TagValue);
    AddUsefulInformationToAnnotatedFormula(AnnotatedFormula,Signature,VerifiedTag);
}
//-------------------------------------------------------------------------------------------------
int VerifiedAnnotatedFormula(ANNOTATEDFORMULA AnnotatedFormula,char * VerifiedTag) {

    String Local;

    if (VerifiedTag == NULL) {
        VerifiedTag = Local;
    }
    return(GetUsefulInfoTerm(AnnotatedFormula,"verified",1,VerifiedTag) != NULL);
}
//-------------------------------------------------------------------------------------------------
//----Copied from TPTP4X
void NumberNamesFormulae(LISTNODE Head,char * Prefix,int Digits) {

    SuperString OldName;
    SuperString MidName;
    SuperString NewName;
    int Index;
    String Format;

    sprintf(Format,"%%s_%s%%0%dd",Prefix,Digits);
    Index = 1;
    while (Head != NULL) {
        if (LogicalAnnotatedFormula(Head->AnnotatedFormula)) {
            GetName(Head->AnnotatedFormula,OldName);
//----Previously quoted and number names have to be quoted (now)
            if (OldName[0] == '\'' || isdigit(OldName[0])) {
                if (OldName[0] == '\'') {
                    strcpy(MidName,&OldName[1]);
                    MidName[strlen(MidName) - 1] = '\0';
                } else {
                    strcpy(MidName,OldName);
                }
                NewName[0] = '\'';
                sprintf(&NewName[1],Format,MidName,Index);
                strcat(NewName,"'");
            } else {
                sprintf(NewName,Format,OldName,Index);
            }
            assert(SetName(Head->AnnotatedFormula,NewName));
        }
        Head = Head->Next;
        Index++;
    }
}
//-------------------------------------------------------------------------------------------------
char * OutputPrefixForQuietness(OptionsType Options) {

    if (Options.Quietness <= 1) {
        return(" ");
    } else {
        return(NULL);
    }
}
//-------------------------------------------------------------------------------------------------
void FlipExternalSystemFlag(OptionsType Options,ANNOTATEDFORMULA AnnotatedFormula,
char * ExternalSystem,char * Flag,int AddOrRemove,SIGNATURE Signature) {

    if (Options.GenerateObligations || Options.GenerateLambdaPiFiles || 
Options.GenerateDeduktiFiles) {
        if (strstr(Options.THMProver,ExternalSystem) == Options.THMProver) {
            if (AddOrRemove) {
                AddUsefulInformationToAnnotatedFormula(AnnotatedFormula,Signature,Flag);
            } else {
                RemoveUsefulInformationFromAnnotatedFormula(AnnotatedFormula,Signature,Flag);
            }
        }
    }
}
//-------------------------------------------------------------------------------------------------
void WriteLPDKSystemRequires(OptionsType Options,FILE * Handle) {

    if (Options.GenerateLambdaPiFiles) {
        WriteLPSystemRequires(Options,Handle,"InferenceStep");
    } else if (Options.GenerateDeduktiFiles) {
        WriteDKSystemRequires(Options,Handle,"InferenceStep");
    }
}
//-------------------------------------------------------------------------------------------------
void WriteLPDKParentRequires(OptionsType Options,FILE * Handle,char * FileName,char * Suffix) {

    if (Options.GenerateLambdaPiFiles) {
        fprintf(Handle,"require %s.%s%s;\n",Options.RootPath,FileName,Suffix);
    } else if (Options.GenerateDeduktiFiles) {
        fprintf(Handle,"#REQUIRE %s%s.\n",FileName,Suffix);
    }
}
//-------------------------------------------------------------------------------------------------
int GDVCheckTheorem(OptionsType Options,SIGNATURE Signature,ANNOTATEDFORMULA BeingVerified,
LISTNODE Axioms,ANNOTATEDFORMULA Conjecture,char * FileBaseName,char * Extension) {

    String UserFileName;
    String OutputFileName;
    int SystemOnTPTPResult;
    String Command;
    String NewName;
    String AxiomVerificationFileName;
    String DamnItINeedOne;
    String VerifiedTag;
    String VerifiedFileTag;
    TERM VerifiedFileTerm;
    String LPFileName;
    FILE * LPFileHandle;

    strcpy(UserFileName,FileBaseName);
    strcat(UserFileName,"_");
    strcat(UserFileName,Extension);

//DEBUG printf("About to do SystemOnTPTP\n");fflush(stdout);
    SystemOnTPTPResult = SystemOnTPTP(Axioms,Conjecture,Options.THMProver,"Theorem",
Options.CheckConverses,Options.CSAProver,"CounterSatisfiable",Options.TimeLimit,
OutputPrefixForQuietness(Options),"-force",Options.KeepFiles,Options.KeepFilesDirectory,
UserFileName,OutputFileName,Options.UseLocalSoT);
//DEBUG printf("Did SystemOnTPTP got %d\n",SystemOnTPTPResult);fflush(stdout);
    if (Options.TimeLimit != 0 && Options.KeepFiles) {
        if (SystemOnTPTPResult == 1) {
//----Success, if keeping files then note the file (used by LamdaPi below, but generally useful)
            if (Options.KeepFiles) {
//----Add ''s needed for TPTP
                sprintf(VerifiedFileTag,"verified_file('%s')",UserFileName);
                AddUsefulInformationToAnnotatedFormula(BeingVerified,Signature,VerifiedFileTag);
            }
//----For LambdaPi extract the .lp part
            if (Options.GenerateLambdaPiFiles || Options.GenerateDeduktiFiles) {
                sprintf(LPFileName,"%s/%s.%s",Options.KeepFilesDirectory,UserFileName,
Options.GenerateLambdaPiFiles ? "lp" : "dk");
                if ((LPFileHandle = fopen(LPFileName,"w")) == NULL) {
                    QPRINTF(Options,2)("FAILURE: Cannot open '%s' for writing\n",LPFileName);
                    return(0);
                }
//----Require all parents that are derived, to make a full proof
                while (Axioms != NULL) {
                    strcpy(AxiomVerificationFileName,"");
                    if (LogicalAnnotatedFormulaWithRole(Axioms->AnnotatedFormula,logical_formula) &&
VerifiedAnnotatedFormula(Axioms->AnnotatedFormula,VerifiedTag)) {
                        if ((VerifiedFileTerm = GetUsefulInfoTERM(Axioms->AnnotatedFormula,
"verified_file",1)) != NULL) {
                            strcpy(AxiomVerificationFileName,GetSymbol(GetArguments(
VerifiedFileTerm)[0]));
//----Strip off the ''s needed for TPTP
                            if (AxiomVerificationFileName[0] == '\'') {
                                strcpy(DamnItINeedOne,AxiomVerificationFileName+1);
//DEBUG printf("The file name is initially %s\n",AxiomVerificationFileName);
                                *strchr(DamnItINeedOne,'\'') = '\0';
                                strcpy(AxiomVerificationFileName,DamnItINeedOne);
//DEBUG printf("The file name is finally %s\n",AxiomVerificationFileName);
                            }
                        } else if (!strcmp(VerifiedTag,"thm")) {
//----Fall back on the axiom name plus _thm
                            strcpy(AxiomVerificationFileName,GetName(Axioms->AnnotatedFormula,
NULL));
                            strcat(AxiomVerificationFileName,"_thm");
                        }
//----If got a file (or guessed it) then require it
                        if (strcmp(AxiomVerificationFileName,"")) {
                            WriteLPDKParentRequires(Options,LPFileHandle,AxiomVerificationFileName,
"");
                        }
                    }
                    Axioms = Axioms->Next;
                }
//----If negated conjecture (starts neg_) with status(cth), require the ceq reverse check. This
//----is very hacky and hopeful there is no accidental clash.
//----Nope, it makes LambdaPi unhappy to have two proofs of the same formula
//     String NegName;
//     String SZSStatus;
//                 if (strstr(GetName(Conjecture,NegName),"neg_") == NegName &&
// GetSZSStatusForVerification(Options,Conjecture,NULL,SZSStatus) != NULL && 
// !strcmp(SZSStatus,"cth")) {
//                     WriteLPDKParentRequires(Options,LPFileHandle,FileBaseName,"_ceq_thm");
//                 }
                WriteLPDKSystemRequires(Options,LPFileHandle);
                fclose(LPFileHandle);
                sprintf(Command,
"sed -e '1,/SZS output start/d' -e '/SZS output end/,$d' %s >> %s",OutputFileName,LPFileName);
                RunSystemCommand(Command);
            }
//----Failure - save the failure output as .f
        } else {
            strcpy(NewName,OutputFileName);
            NewName[strlen(NewName)-1] = 'f';
//DEBUG printf("Try to rename %s to %s\n",OutputFileName,Command);
            if (rename(OutputFileName,NewName) != 0) {
                QPRINTF(Options,4)("  ERROR: Could not rename %s to %s\n",OutputFileName,NewName);
                exit(EXIT_FAILURE);
            }
        }
    }
    return(SystemOnTPTPResult);
}
//-------------------------------------------------------------------------------------------------
int GDVCheckSatisfiable(OptionsType Options,LISTNODE Formulae,char * FileBaseName,
char * Extension) {

    String UserFileName;
    String OutputFileName;
    String ProblemFileName;
    String NewName;
    int CheckResult;
    FILE * Handle;
    SyntaxType Syntax;

    strcpy(UserFileName,FileBaseName);
    strcat(UserFileName,"_");
    strcat(UserFileName,Extension);

//----Quick check for no formulae - always satisfiable
    if (!Options.GenerateObligations && Formulae == NULL) {
        if (Options.KeepFiles && Options.TimeLimit != 0) {
            strcat(UserFileName,"_all");
//----If something goes wrong MakeProblemFile reports an error
            MakeProblemFile(Options.KeepFilesDirectory,UserFileName,".p",ProblemFileName,Formulae,
axiom,NULL,conjecture);
            strcat(UserFileName,".s");
            SystemOnTPTPFileName(Options.KeepFilesDirectory,UserFileName,NULL,OutputFileName);
            if ((Handle = OpenFileInMode(OutputFileName,"w")) != NULL) {
                fprintf(Handle,"%% SZS status Satisfiable for %s\n",ProblemFileName);
                fprintf(Handle,
"%%----The %s formulae are satisfiable in every interpretation\n",FileBaseName);
                fclose(Handle);
            }
        }
        return(1);
    }

    if ((Syntax = GetListSyntax(Formulae)) == tptp_cnf || Syntax == tptp_fof || 
Syntax == tptp_tff) {
//----Quick check for positive interpretation
        if (!Options.GenerateObligations && 
//----LambdaPi does not represent models
//!Options.GenerateLambdaPiFiles &&
ListOfAnnotatedFormulaTrueInInterpretation(Formulae,positive)) {
            if (Options.KeepFiles && Options.TimeLimit != 0) {
                strcat(UserFileName,"_positive");
                MakeProblemFile(Options.KeepFilesDirectory,UserFileName,".p",ProblemFileName,
Formulae,axiom,NULL,conjecture);
                strcat(UserFileName,".s");
                SystemOnTPTPFileName(Options.KeepFilesDirectory,UserFileName,NULL,OutputFileName);
                if ((Handle = OpenFileInMode(OutputFileName,"w")) != NULL) {
                    fprintf(Handle,"%% SZS status Satisfiable\n");
                    fprintf(Handle,
"%%----The %s formulae are satisfiable in the positive interpretation\n",FileBaseName);
                    fclose(Handle);
                }
            }
            return(1);
//----Quick check for negative interpretation
        } else if (!Options.GenerateObligations && 
ListOfAnnotatedFormulaTrueInInterpretation(Formulae,negative)) {
            if (Options.KeepFiles && Options.TimeLimit != 0) {
                strcat(UserFileName,"_negative");
                MakeProblemFile(Options.KeepFilesDirectory,UserFileName,".p",ProblemFileName,
Formulae,axiom,NULL,conjecture);
                strcat(UserFileName,".s");
                SystemOnTPTPFileName(Options.KeepFilesDirectory,UserFileName,NULL,OutputFileName);
                if ((Handle = OpenFileInMode(OutputFileName,"w")) != NULL) {
                    fprintf(Handle,"%% SZS status Satisfiable\n");
                    fprintf(Handle,
"%%----The %s formulae are satisfiable in the negative interpretation\n",FileBaseName);
                    fclose(Handle);
                }
            }
            return(1);
        } 
    }

//----Try satisfiability checker
    strcat(UserFileName,"_model");
    CheckResult = SystemOnTPTP(Formulae,NULL,Options.SATChecker,"Satisfiable",
//----Always check for converses, ignore Options.CheckConverses. Sadly if the SAT checker finds
//----UNS, the UNS check gets run anyway in SystemOnTPTP because the SAT checker is not trusted
//----for UNS (and vice versa).
1,Options.UNSChecker,"Unsatisfiable",Options.TimeLimit,
OutputPrefixForQuietness(Options),"-force",Options.KeepFiles,Options.KeepFilesDirectory,
UserFileName,OutputFileName,Options.UseLocalSoT);
//DEBUG printf("SAT checker returned %d for %s\n",CheckResult,OutputFileName);fflush(stdout);
    if (Options.TimeLimit != 0 && Options.KeepFiles && CheckResult == 0) {
        strcpy(NewName,OutputFileName);
        NewName[strlen(NewName)-1] = 'f';
//DEBUG printf("Try to rename %s to %s\n",OutputFileName,NewName);
        if (rename(OutputFileName,NewName) != 0) {
            QPRINTF(Options,4)("  ERROR: Could not rename %s to %s\n",OutputFileName,NewName);
            exit(EXIT_FAILURE);
        }
    }
    return(CheckResult);
}
//-------------------------------------------------------------------------------------------------
int CorrectlyInferred(OptionsType Options,SIGNATURE Signature,ANNOTATEDFORMULA BeingVerified,
ANNOTATEDFORMULA Target,char * FormulaName,LISTNODE ParentAnnotatedFormulae,char * ParentNames,
char * SZSStatus,char * FileBaseName,int OutcomeQuietness,char * Comment) {

    extern int GlobalInterrupted;
    extern int GlobalNotVerifiedSteps;
    OptionsType OutcomeOptions;
    int Correct;
    int ConverseCorrect;
    ANNOTATEDFORMULA NewTarget;
    LISTNODE ConverseParentNode;
    LISTNODE TrustedSkolemized;
    int CheckResult;
    String SZSFileBaseName;
    String TargetName,NewTargetName;

//----Bail early for impossible cases with no parents
    if (ParentAnnotatedFormulae == NULL &&
(!strcmp(SZSStatus,"esa") || !strcmp(SZSStatus,"ecs") || !strcmp(SZSStatus,"ceq") ||
!strcmp(SZSStatus,"eqv"))) {
        QPRINTF(Options,2)("FAILURE: '%s' cannot be '%s' with no parents\n",FormulaName,
SZSStatus);
        return(0);
    }
    OutcomeOptions = Options;
//----Suppress output as required
    if (OutcomeQuietness >= 0) {
        OutcomeOptions.Quietness = OutcomeQuietness;
    }

//---Maybe verifying something other than the Target
    if (BeingVerified == NULL) {
        BeingVerified = Target;
    }

    if (!strcmp(SZSStatus,"thm") || !strcmp(SZSStatus,"cth")) {
        if (Options.CheckParentRelevance) {
//----Silence during parent relevance checks
            OutcomeOptions.Quietness = 3;
            CheckResult = GDVCheckSatisfiable(OutcomeOptions,ParentAnnotatedFormulae,FileBaseName,
"parents_sat");
//----Unsilence
            if (OutcomeQuietness >= 0) {
                OutcomeOptions.Quietness = OutcomeQuietness;
            } else {
                OutcomeOptions.Quietness = Options.Quietness;
            }
            if (CheckResult == 1) {
                Correct = 1;
                QPRINTF(OutcomeOptions,1)(
"SUCCESS: '%s' has SAT parents '%s' %s\n",FormulaName,ParentNames,Comment != NULL?Comment:"");
//----Looked for UNS and didn't find it, so that's also OK
            } else if (CheckResult == 0) {
                Correct = 1;
                QPRINTF(OutcomeOptions,1)(
"SUCCESS: '%s' does not have UNS parents '%s' %s\n",FormulaName,ParentNames,
Comment != NULL?Comment:"");
            } else {
//----Horrible hack to avoid warning during ESA checks
                if (Comment == NULL || strstr(Comment," esa)") == NULL) {
                    QPRINTF(OutcomeOptions,2)(
"WARNING: '%s' has UNS parents '%s' %s\n",FormulaName,ParentNames,Comment != NULL?Comment:"");
                }
                Correct = 1;
            }
        } else {
            Correct = 1;
        }

        if (!GlobalInterrupted && (Correct || Options.ForceContinue)) {
//----Negate the target if cth, otherwise like thm
            if (!strcmp(SZSStatus,"cth")) {
                Negate(BeingVerified,0);
                GetName(BeingVerified,TargetName);
                strcpy(NewTargetName,"neg_");
                strcat(NewTargetName,TargetName);
                SetName(BeingVerified,NewTargetName);
            }
            if ((CheckResult = GDVCheckTheorem(Options,Signature,BeingVerified,
ParentAnnotatedFormulae,Target,FileBaseName,"thm")) == 1) {
                Correct = 1;
                if (Options.GenerateObligations) {
                    QPRINTF(OutcomeOptions,2)(
"CREATED: Obligation to verify that '%s' is a %s",FormulaName,SZSStatus);
                } else {
                    QPRINTF(OutcomeOptions,2)("SUCCESS: '%s' is a %s", FormulaName,SZSStatus);
                }
            } else {
                Correct = 0;
                if (CheckResult == 0) {
                    QPRINTF(OutcomeOptions,2)("FAILURE: '%s' fails to be a %s",FormulaName,
SZSStatus);
                    GlobalNotVerifiedSteps++;
                } else {
                    QPRINTF(OutcomeOptions,2)("FAILURE: '%s' is not a %s",FormulaName,SZSStatus);
                }
            }
            if (ParentNames != NULL) {
                QPRINTF(OutcomeOptions,2)(" of '%s'",ParentNames);
            }
            if (Comment != NULL) {
                QPRINTF(OutcomeOptions,2)(" %s",Comment);
            }
            QPRINTF(OutcomeOptions,2)("\n");
            fflush(stdout);
            if (!strcmp(SZSStatus,"cth")) {
                Negate(BeingVerified,1);
                SetName(BeingVerified,TargetName);
            }
        }
        return(Correct);

    } else if (!strcmp(SZSStatus,"eqv") || !strcmp(SZSStatus,"ceq")) {
        if (!strcmp(SZSStatus,"eqv")) {
            Correct = CorrectlyInferred(Options,Signature,BeingVerified,Target,FormulaName,
ParentAnnotatedFormulae,ParentNames,"thm",FileBaseName,2,"(forwards eqv)");
        } else {
//----Add -conj tag if in the LambdaPi/Dedukti world and using ZenonModulo
            Correct = CorrectlyInferred(Options,Signature,BeingVerified,Target,FormulaName,
ParentAnnotatedFormulae,ParentNames,"cth",FileBaseName,2,"(forwards ceq)");
        }
//----This is the converse check. Assume inferred node has a single real parent - the rest are 
//----types and definitions. That last parent becomes the new target, and the old target becomes 
//----the parent. Scan down to the last parent node to find that real parent. 
        ConverseParentNode = ParentAnnotatedFormulae;
        while (ConverseParentNode->Next != NULL) {
            ConverseParentNode = ConverseParentNode->Next;
        }
        NewTarget = ConverseParentNode->AnnotatedFormula;
        ConverseParentNode->AnnotatedFormula = Target;
        strcpy(SZSFileBaseName,FileBaseName);
        strcat(SZSFileBaseName,"_");
        strcat(SZSFileBaseName,SZSStatus);
        if (!strcmp(SZSStatus,"eqv")) {
            ConverseCorrect = CorrectlyInferred(Options,Signature,Target,NewTarget,
GetName(NewTarget,NULL),ParentAnnotatedFormulae,GetName(Target,NULL),"thm",SZSFileBaseName,2,
"(backwards eqv)");
        } else {
            Negate(Target,0);
            GetName(Target,TargetName);
            strcpy(NewTargetName,"neg_");
            strcat(NewTargetName,TargetName);
            SetName(Target,NewTargetName);
            ConverseCorrect = CorrectlyInferred(Options,Signature,Target,NewTarget,
GetName(NewTarget,NULL),ParentAnnotatedFormulae,GetName(Target,NULL),"thm",SZSFileBaseName,2,
"(backwards ceq)");
            Negate(Target,1);
            SetName(Target,TargetName);
        }
//----Deconverse the formulae
        ConverseParentNode->AnnotatedFormula = NewTarget;
        if (Options.TimeLimit == 0) {
            QPRINTF(Options,2)(
"CREATED: Obligations to verify that '%s' is a %s of '%s'\n", FormulaName,SZSStatus,ParentNames);
            return(1);
        } else {
//----Accept either, but if only one, then it's incomplete
            if (Correct && ConverseCorrect) {
                QPRINTF(Options,2)(
"SUCCESS: '%s' is a %s of '%s'\n", FormulaName,SZSStatus,ParentNames);
                return(1);
            } else {
                if (Correct || ConverseCorrect) {
                    QPRINTF(Options,2)(
"FAILURE: '%s' fails in the %s direction to be a %s of '%s'\n", FormulaName,
!Correct ? "forward" : "backward",SZSStatus,ParentNames);
                } else {
                    QPRINTF(Options,2)(
"FAILURE: '%s' fails in both directions to be a %s of '%s'\n", FormulaName,SZSStatus,ParentNames);
                }
//----Failure either way is failure
                return(0);
            }
        }

    } else if (!strcmp(SZSStatus,"esa")) {
//----First try a THM check (succeeds if ASk formula has been added)
        FlipExternalSystemFlag(Options,Target,"ZenonModulo",GetConjTag(Options),1,Signature);
        FlipExternalSystemFlag(Options,Target,"Leo-III-LP","gdv_skolemize",1,Signature);
        Correct = CorrectlyInferred(Options,Signature,NULL,Target,FormulaName,
ParentAnnotatedFormulae,ParentNames,"thm",FileBaseName,2,"(forwards esa)");
        FlipExternalSystemFlag(Options,Target,"ZenonModulo",GetConjTag(Options),0,Signature);
        FlipExternalSystemFlag(Options,Target,"Leo-III-LP","gdv_skolemize",0,Signature);
//----This is the reverse check. Assume inferred node has a single real parent - the rest are 
//----types and definitions, and the ASked Skolemization formula. That last parent becomes the 
//----new target, and the old target becomes the parent. Scan down to the last parent node to 
//----find that real parent. Note that if an ASked parent has been added, it will be last. Must
//----stop before then - look for the _ASked suffix.
        ConverseParentNode = ParentAnnotatedFormulae;
        while (ConverseParentNode->Next != NULL && 
strstr(GetName(ConverseParentNode->Next->AnnotatedFormula,NULL),"_ASked") == NULL) {
            ConverseParentNode = ConverseParentNode->Next;
        }
//----If not correct with ASked on forward, then failure
        if (!Correct && ConverseParentNode->Next != NULL) {
            QPRINTF(Options,2)(
"FAILURE: '%s' fails in the forwards direction (with ASked) to be a %s of '%s'\n", FormulaName,
SZSStatus,ParentNames);
            return(0);
        }
//----Unhook the trusted Skolemized for the reverse check
        if (ConverseParentNode->Next != NULL) {
            TrustedSkolemized = ConverseParentNode->Next;
            ConverseParentNode->Next = NULL;
        } else {
            TrustedSkolemized = NULL;
        }
        NewTarget = ConverseParentNode->AnnotatedFormula;
        ConverseParentNode->AnnotatedFormula = Target;
        strcpy(SZSFileBaseName,FileBaseName);
        strcat(SZSFileBaseName,"_esa");
//----Add -conj tag if in the LambdaPi world and using ZenonModulo
        FlipExternalSystemFlag(Options,Target,"ZenonModulo",GetConjTag(Options),1,Signature);
        ConverseCorrect = CorrectlyInferred(Options,Signature,Target,NewTarget,
GetName(NewTarget,NULL),ParentAnnotatedFormulae,GetName(Target,NULL),"thm",SZSFileBaseName,2,
"(backwards esa)");
        FlipExternalSystemFlag(Options,Target,"ZenonModulo",GetConjTag(Options),0,Signature);
        ConverseParentNode->AnnotatedFormula = NewTarget;
//----Put the trusted Skolemized back if it was there.
        if (TrustedSkolemized != NULL) {
            ConverseParentNode->Next = TrustedSkolemized;
        }
        if (Options.TimeLimit == 0) {
            QPRINTF(Options,2)(
"CREATED: Obligations to verify that '%s' is a %s of '%s'\n", FormulaName,SZSStatus,ParentNames);
            return(1);
        } else {
//----Accept either, but if only one, then it's incomplete
            if (Correct && ConverseCorrect) {
                QPRINTF(Options,2)(
"SUCCESS: '%s' is a %s of '%s'\n", FormulaName,SZSStatus,ParentNames);
                return(1);
            } else if (Correct || ConverseCorrect) {
                if (Options.Unacceptability > 1) {
                    QPRINTF(Options,2)(
" DANGER: '%s' fails in the %s direction to be a %s of '%s'\n", FormulaName,
!Correct ? "forward" : "backward",SZSStatus,ParentNames);
                    QPRINTF(Options,2)(
" ASSUME: %s is a %s of %s\n", FormulaName,SZSStatus,ParentNames);
                    GlobalNotVerifiedSteps++;
                    return(1);
                } else {
                    QPRINTF(Options,2)(
"FAILURE: '%s' fails in the %s direction to be a %s of '%s'\n", FormulaName,
!Correct ? "forward" : "backward",SZSStatus,ParentNames);
                    return(0);
                }
            } else {
                QPRINTF(Options,2)(
"FAILURE: '%s' fails in both directions to be a %s of '%s'\n", FormulaName,SZSStatus,ParentNames);
                return(0);
            }
        }

    } else if (!strcmp(SZSStatus,"ecs")) {
//----First try a CTH check and also try the weak reverse check.
        Correct = CorrectlyInferred(Options,Signature,NULL,Target,FormulaName,
ParentAnnotatedFormulae,ParentNames,"cth",FileBaseName,2,"(forwards ecs)");
//----This is the weak reverse check. Assume ECS nodes have a single real parent - the rest are 
//----THF types and definitions. That parent becomes the new target, and the old target becomes 
//----the parent. Scan down to the last parent node to find that real parent.
        ConverseParentNode = ParentAnnotatedFormulae;
        while (ConverseParentNode->Next != NULL) {
            ConverseParentNode = ConverseParentNode->Next;
        }
        NewTarget = ConverseParentNode->AnnotatedFormula;
        ConverseParentNode->AnnotatedFormula = Target;
        strcpy(SZSFileBaseName,FileBaseName);
        strcat(SZSFileBaseName,"_ecs");
        ConverseCorrect = CorrectlyInferred(Options,Signature,Target,NewTarget,
GetName(NewTarget,NULL),ParentAnnotatedFormulae,GetName(Target,NULL),"cth",SZSFileBaseName,2,
"(backwards ecs)");
        ConverseParentNode->AnnotatedFormula = NewTarget;
//----Accept either, but if only one, then it's incomplete
        if (Correct || ConverseCorrect) {
            if (Correct && ConverseCorrect) {
                QPRINTF(Options,2)(
"SUCCESS: '%s' is a %s of '%s'\n", FormulaName,SZSStatus,ParentNames);
            } else {
                QPRINTF(Options,2)(" DANGER: Incomplete check of SZS status ecs\n");
                QPRINTF(Options,2)(
" ASSUME: '%s' is a %s of '%s'\n", FormulaName,SZSStatus,ParentNames);
            }
            return(1);
        } else {
            QPRINTF(Options,2)(
"FAILURE: '%s' fails to be a %s of '%s'\n", FormulaName,SZSStatus,ParentNames);
            return(0);
        }
    } else {
        QPRINTF(Options,1)("WARNING: Cannot cope with SZS status %s\n",SZSStatus);
        return(0);
    }
}
//-------------------------------------------------------------------------------------------------
ANNOTATEDFORMULA MakeSplitDefinitionFor(ANNOTATEDFORMULA SplitChild,SIGNATURE Signature) {

    String FormulaName;
    ANNOTATEDFORMULA SplitDefinition;
    FORMULA Formula;
    String CreatorString;

//----Check it is a disjunction
    Formula = SplitChild->AnnotatedFormulaUnion.AnnotatedTSTPFormula.
FormulaWithVariables->Formula;
    if (Formula->Type != binary || 
Formula->FormulaUnion.BinaryFormula.Connective != disjunction || 
Formula->FormulaUnion.BinaryFormula.LHS->Type != atom ||
GetArity(Formula->FormulaUnion.BinaryFormula.LHS->FormulaUnion.Atom) != 0) {
        return(NULL);
    }

    strcpy(FormulaName,GetSymbol(Formula->FormulaUnion.BinaryFormula.LHS->FormulaUnion.Atom));
    strcat(FormulaName,"_defn");
    SplitDefinition = DuplicateAnnotatedFormula(SplitChild,Signature);
    Formula = SplitDefinition->AnnotatedFormulaUnion.AnnotatedTSTPFormula.
FormulaWithVariables->Formula;
    SetSyntax(SplitDefinition,tptp_fof);
    SetName(SplitDefinition,FormulaName);
    SetStatus(SplitDefinition,definition,NULL);
    Formula->FormulaUnion.BinaryFormula.Connective = equivalence;
    QuantifyFormula(&(Formula->FormulaUnion.BinaryFormula.RHS),universal,
SplitDefinition->AnnotatedFormulaUnion.AnnotatedTSTPFormula.FormulaWithVariables->Variables);
    NegateFormula(&(Formula->FormulaUnion.BinaryFormula.RHS));
    EnsureShortForm(SplitDefinition,Signature);
    sprintf(CreatorString,"introduced(definition,[esplit_defn(%s)],[])",GetName(SplitChild,NULL));
    SetSourceFromString(SplitDefinition,Signature,CreatorString);

    return(SplitDefinition);
}
//-------------------------------------------------------------------------------------------------
int MakeESplitDefinitions(OptionsType Options,LISTNODE Head,SIGNATURE
Signature,LISTNODE * SplitDefinitions) {

    LISTNODE Target;
    LISTNODE Sibling;
    LISTNODE SplitSiblings;
    int OKSoFar;
    String InferenceRule;
    String InferenceInfo;
    String ProcessedTag;
    String AllParentNames;
    String ParentName;
    String SiblingName;
    String AllSiblingParentNames;
    ANNOTATEDFORMULA SplitDefinition;
    String SplitSiblingsNames;

    *SplitDefinitions = NULL;
    OKSoFar = 1;
    Target = Head;
    while (OKSoFar && Target != NULL) {
        GetName(Target->AnnotatedFormula,SiblingName);
//----Check if derived by an esplit and not already processed
        GetInferenceRule(Target->AnnotatedFormula,InferenceRule);
        if (GetInferenceInfoTerm(Target->AnnotatedFormula,InferenceRule,InferenceInfo) != NULL && 
ExtractTermArguments(InferenceInfo) && strstr(InferenceInfo,"esplit,") == InferenceInfo && 
GetUsefulInfoTerm(Target->AnnotatedFormula,"psuedo_split_from",1,ProcessedTag) == NULL) {
//----Get the split parent
            GetNodeParentNames(Target->AnnotatedFormula,0,AllParentNames);
//----Crude check that there's just one parent
            if (strchr(AllParentNames,'\n') != strrchr(AllParentNames,'\n')) {
                QPRINTF(Options,2)(
"FAILURE: '%s' has been esplit without defns from more than one parent\n",SiblingName);
                OKSoFar = 0;
            } else {
                SplitSiblings = NULL;
                AddListNode(&SplitSiblings,SplitSiblings,Target->AnnotatedFormula);

                strcpy(ParentName,AllParentNames);
                *strchr(ParentName,'\n') = '\0';
                sprintf(ProcessedTag,"psuedo_split_from(%s)",ParentName);
                AddUsefulInformationToAnnotatedFormula(Target->AnnotatedFormula,Signature,
ProcessedTag);

                strcpy(SplitSiblingsNames,"psuedo_split_to(");
                strcat(SplitSiblingsNames,SiblingName);

//----Go through and look for split siblings (with same parent)
                Sibling = Target->Next;
                while (OKSoFar && Sibling != NULL) {
                    if (GetInferenceInfoTerm(Sibling->AnnotatedFormula,InferenceRule,
InferenceInfo) != NULL && ExtractTermArguments(InferenceInfo) &&
strstr(InferenceInfo,"esplit,") == InferenceInfo && 
GetUsefulInfoTerm(Sibling->AnnotatedFormula,"psuedo_split_from",1,ProcessedTag) == NULL) {
                        GetName(Sibling->AnnotatedFormula,SiblingName);
                        GetNodeParentNames(Sibling->AnnotatedFormula,0,AllSiblingParentNames);
//----Another sibling
                        if (!strcmp(AllParentNames,AllSiblingParentNames)) {
                            AddListNode(&SplitSiblings,SplitSiblings,Sibling->AnnotatedFormula);
                            AddUsefulInformationToAnnotatedFormula(Sibling->AnnotatedFormula,
Signature,ProcessedTag);
                            strcat(SplitSiblingsNames,",");
                            strcat(SplitSiblingsNames,SiblingName);
                        }
                    }
                    Sibling = Sibling->Next;
                }
                strcat(SplitSiblingsNames,")");
                AddUsefulInformationToAnnotatedFormula(
GetAnnotatedFormulaFromListByName(Head,ParentName),Signature,SplitSiblingsNames);

//----Make the definitions for all except the first in the list (which was the last found and I 
//----assume to be the link clause)
                Sibling = SplitSiblings->Next;
                while (OKSoFar && Sibling != NULL) {
                    GetName(Sibling->AnnotatedFormula,SiblingName);
                    if ((SplitDefinition = MakeSplitDefinitionFor(Sibling->AnnotatedFormula,
Signature)) == NULL) {
                        QPRINTF(Options,2)(
"FAILURE: '%s' cannot be converted to a split definition\n",SiblingName);
                    } else {
                        AddListNode(SplitDefinitions,*SplitDefinitions,SplitDefinition);
                        sprintf(ProcessedTag,"esplit_defn(%s)",GetName(SplitDefinition,NULL));
                        AddUsefulInformationToAnnotatedFormula(Sibling->AnnotatedFormula,Signature,
ProcessedTag);
                    }
                    Sibling = Sibling->Next;
                }
                FreeListOfAnnotatedFormulae(&SplitSiblings,Signature);
            }
        }
    Target = Target->Next;
    }

    if (!OKSoFar) {
        FreeListOfAnnotatedFormulae(SplitDefinitions,Signature);
    }

//DEBUG PrintListOfAnnotatedTSTPNodes(stdout,*SplitDefinitions,tptp,1);

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int InsertExplicitSplitInfo(OptionsType Options,LISTNODE Head,SIGNATURE Signature,
int * NumberOfExplicitSplits) {

    int OKSoFar;
    LISTNODE Target;
    LISTNODE Sibling;
    String InferenceRule;
    String InferenceInfo;
    String ProcessedTag;
    String AllParentNames;
    StringParts ParentNames = NULL;
    String SiblingName;
    String AllSiblingParentNames;
    String SplitSiblingsNames;
    StringParts SiblingParentNames = NULL;
    int NumberOfSiblingParents;
    int NumberOfSplitChildren;
    int NextChildFound;
    int NumberOfParents;

    OKSoFar = 1;
    *NumberOfExplicitSplits = 0;
    Target = Head;
    while (OKSoFar && Target != NULL) {
//----Check if derived by a split and not already processed
        if (GetInferenceRule(Target->AnnotatedFormula,InferenceRule) != NULL &&
GetInferenceInfoTerm(Target->AnnotatedFormula,InferenceRule,InferenceInfo) != NULL && 
ExtractTermArguments(InferenceInfo) && strstr(InferenceInfo,"split,") == InferenceInfo && 
GetUsefulInfoTerm(Target->AnnotatedFormula,"explicit_split_from",1,ProcessedTag) == NULL) {
            GetNodeParentNames(Target->AnnotatedFormula,0,AllParentNames);
            FreeStringParts(&ParentNames);
            NumberOfParents = Tokenize(AllParentNames,&ParentNames,"\n");
//----Check that there's just one parent
            if (NumberOfParents > 2 ||
(NumberOfParents == 2 && 
 !FalseAnnotatedFormula(GetAnnotatedFormulaFromListByName(Head,ParentNames[0])) && 
 !FalseAnnotatedFormula(GetAnnotatedFormulaFromListByName(Head,ParentNames[1])))) {
                QPRINTF(Options,2)(
"FAILURE: %s has been split from more than one parent\n",SiblingName);
                OKSoFar = 0;
            }
            if (NumberOfParents == 1 && OKSoFar) {
                (*NumberOfExplicitSplits)++;
                sprintf(ProcessedTag,"explicit_split_from(%s)",ParentNames[0]);
                AddUsefulInformationToAnnotatedFormula(Target->AnnotatedFormula,Signature,
ProcessedTag);
                strcpy(SplitSiblingsNames,"explicit_split_to(");
                strcat(SplitSiblingsNames,SiblingName);

//----Look for the other children next
                NumberOfSplitChildren = 1;
//----Go through and look for split siblings (with same parent)
                Sibling = Target->Next;
                do {
                    NextChildFound = 0;
                    while (OKSoFar && !NextChildFound && Sibling != NULL) {
                        if (GetInferenceInfoTerm(Sibling->AnnotatedFormula,
InferenceRule,InferenceInfo) != NULL && ExtractTermArguments(InferenceInfo) &&
strstr(InferenceInfo,"split,") == InferenceInfo && 
GetUsefulInfoTerm(Sibling->AnnotatedFormula,"psuedo_split_from",1,ProcessedTag) == NULL) {
//----Check it's split from the same parent
                            GetName(Sibling->AnnotatedFormula,SiblingName);
                            GetNodeParentNames(Sibling->AnnotatedFormula,0,AllSiblingParentNames);
                            FreeStringParts(&SiblingParentNames);
                            NumberOfSiblingParents = Tokenize(AllSiblingParentNames,
&SiblingParentNames,"\n");
                            if (NumberOfSiblingParents == 1 &&
!strcmp(ParentNames[0],SiblingParentNames[0])) {
                                AddUsefulInformationToAnnotatedFormula(
Sibling->AnnotatedFormula,Signature,ProcessedTag);
                                strcat(SplitSiblingsNames,",");
                                strcat(SplitSiblingsNames,SiblingName);
                                NumberOfSplitChildren++;
                                NextChildFound = 1;
                            }
                        }
                        Sibling = Sibling->Next;
                    }
                } while (NextChildFound);
                strcat(SplitSiblingsNames,")");
                if (NumberOfSplitChildren == 1) {
                    QPRINTF(Options,2)(
"FAILURE: %s has only one split child\n",ParentNames[0]);
                    OKSoFar = 0;
                } else {
                    AddUsefulInformationToAnnotatedFormula(
GetAnnotatedFormulaFromListByName(Head,ParentNames[0]),Signature,SplitSiblingsNames);
                }
            }
        }
        Target = Target->Next;
    }
    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
//----For each node with a missing parent, remove the inference term
void RemoveLeafInferenceInfo(SIGNATURE Signature,LISTNODE Head) {

    LISTNODE Target;
    BTREENODE BTreeRoot;
    char * AllParentNames;
    StringParts ParentNames = NULL;
    int NumberOfParents;
    int ParentIndex;

    BTreeRoot = ListToBTree(Head);
    Target = Head;
    while (Target != NULL) {
        AllParentNames = GetNodeParentNames(Target->AnnotatedFormula,0,NULL);
        FreeStringParts(&ParentNames);
        NumberOfParents = Tokenize(AllParentNames,&ParentNames,"\n");
        for (ParentIndex=0;ParentIndex<NumberOfParents;ParentIndex++) {
//----Check if parent is missing
            if (GetNodeFromBTreeByAnnotatedFormulaName(&BTreeRoot,ParentNames[ParentIndex]) == 
NULL) {
//----Change to introduced form and bailout - only one missing parent does it. Free the parents.
                FreeTerm(&(Target->AnnotatedFormula->AnnotatedFormulaUnion.AnnotatedTSTPFormula.
Source->Arguments[2]),Signature,NULL);
//----Reduce count of use of inference
                Target->AnnotatedFormula->AnnotatedFormulaUnion.AnnotatedTSTPFormula.Source->
TheSymbol.NonVariable->NumberOfUses--;
//----Set the principle symbol to introduced, arity 3
                Target->AnnotatedFormula->AnnotatedFormulaUnion.AnnotatedTSTPFormula.Source->
TheSymbol.NonVariable = InsertIntoSignature(Signature,non_logical_data,"introduced",3,-1,0,NULL);
                break;
            }
        }
        Free((void **)&AllParentNames);
        Target = Target->Next;
    }
    FreeBTreeOfAnnotatedFormulae(&BTreeRoot,Signature);
}
//-------------------------------------------------------------------------------------------------
//----Checks if the annotated formula is the result of a Skolemization, and if so puts the
//----inference information list in InferenceInfo and returns it. If it's illegal return -1.
int IsASkolemization(OptionsType Options,ANNOTATEDFORMULA AnnotatedFormula,String SkolemSymbol,
String SkolemizedVariable) {

    String InferenceInfo;
    TERM NewSymbolsList;

//----Is it trying to Skolemize
    if (GetInferenceInfoTerm(AnnotatedFormula,"skolemize",InferenceInfo) != NULL) {
        if (
GetSZSStatusForVerification(Options,AnnotatedFormula,NULL) != ESA ||
(NewSymbolsList = GetNewSymbolsList(AnnotatedFormula,"skolem")) == NULL ||
(!ExtractTermArguments(InferenceInfo) &&
//----Cope with old bind() records for now
 GetInferenceInfoTerm(AnnotatedFormula,"bind",InferenceInfo) == NULL)) {
            return(-1);
        } else {
//----Currently assumes one Skolemization at a time.
            strcpy(SkolemSymbol,GetSymbol(NewSymbolsList->Arguments[0]));
//DEBUG printf("The symbol is %s\n",SkolemSymbol);
//----Get the variable that was Skolemized, e.g, X2 from skolemize(X2,esk1_1(X1)
            *strchr(InferenceInfo,',') = '\0';
            strcpy(SkolemizedVariable,InferenceInfo);
//DEBUG printf("The variable is %s\n",SkolemizedVariable);
            return(1);
        }
    } else {
        return(0);
    }
}
//-------------------------------------------------------------------------------------------------
int AddTrustedSkolemizationAxioms(OptionsType Options,LISTNODE * Head,SIGNATURE Signature,
LISTNODE * EpsilonTerms) {

    char FilesDirectoryTemplate[] = "/tmp/ASk-XXXXXX";
    String UserFileName;
    String OutputFileName;
    int SystemOnTPTPResult;
    String Command;
    char * FilesDirectory;
    LISTNODE * PointerToBeenSkolemized;
    LISTNODE BeenSkolemized;
    LISTNODE ParentThatWasSkolemized;
    LISTNODE FakeConjecture;
    LISTNODE ASkReply;
    LISTNODE ASkAxiom;
    String SkolemSymbol;
    String SkolemizedVariable;
    int ValidSkolemization;
    String FakeConjectureForASk;
    LISTNODE ProblemTypes;
    LISTNODE * PrecedingAnnotatedFormulaeNext;
    LISTNODE * AddEpsilonTermHere;
    int OKSoFar;

    if (Options.KeepFiles) {
        FilesDirectory = Options.KeepFilesDirectory;
    } else {
        if ((FilesDirectory = mkdtemp(FilesDirectoryTemplate)) == NULL) {
            QPRINTF(Options,4)("  ERROR: Cannot make a temporary directory for Skolemization\n");
            exit(EXIT_FAILURE);
        }
    }

//----Get a list of all the type formulae
    ProblemTypes = GetListOfAnnotatedFormulaeWithRole(*Head,type,Signature);
    PrecedingAnnotatedFormulaeNext = &ProblemTypes;
    while (*PrecedingAnnotatedFormulaeNext != NULL) {
        PrecedingAnnotatedFormulaeNext = &((*PrecedingAnnotatedFormulaeNext)->Next);
    }

    OKSoFar = 1;
    *EpsilonTerms = NULL;
    AddEpsilonTermHere = EpsilonTerms;
    PointerToBeenSkolemized = Head;
//----I could change all BeenSkolemized to (*PointerToBeenSkolemized)
    BeenSkolemized = *PointerToBeenSkolemized;
    while (OKSoFar && BeenSkolemized != NULL) {
//----Look if inference info contains "skolem,", from the "new_symbols" in, e.g., ...
//----    new_symbols(skolem,[esk1_1]),skolemize(X2,esk1_1(X1))
//----This is the indicator that it's a Skolemization step
//DEBUG printf("Looking to see if this is a Skolemization:\n");fflush(stdout);
//DEBUG PrintAnnotatedTSTPNode(stdout,BeenSkolemized->AnnotatedFormula,tptp,1);fflush(stdout);
        ValidSkolemization = IsASkolemization(Options,BeenSkolemized->AnnotatedFormula,SkolemSymbol,
SkolemizedVariable);
        if (ValidSkolemization < 0) {
            QPRINTF(Options,2)("FAILURE: '%s' has invalid Skolemization records \n",
GetName(BeenSkolemized->AnnotatedFormula,NULL));
            OKSoFar = 0;
        } else if (ValidSkolemization) {
//DEBUG printf("The SkolemSymbol is %s, the SkolemizedVariable is %s, the Skolemized formula is\n",SkolemSymbol,SkolemizedVariable);PrintAnnotatedTSTPNode(stdout,BeenSkolemized->AnnotatedFormula,tptp,1);fflush(stdout);
//----Get the single parent to Skolemize in a trusted way, and the types that might be needed
            if (!GetNodeParentList(BeenSkolemized->AnnotatedFormula,*Head,&ParentThatWasSkolemized,
Signature) || ParentThatWasSkolemized->Next != NULL ) {
                QPRINTF(Options,1)(
"WARNING: Could not get single parent of %s for trusted Skolemizer\n",
GetName(BeenSkolemized->AnnotatedFormula,NULL));
                if (ParentThatWasSkolemized != NULL) {
                    FreeListOfAnnotatedFormulae(&ParentThatWasSkolemized,Signature);
                }
                OKSoFar = 0;
            } else {
//DEBUG printf("The parent that was Skolemized is\n");PrintAnnotatedTSTPNode(stdout,ParentThatWasSkolemized->AnnotatedFormula,tptp,1);fflush(stdout);
//----Add the types etc on the front
                *PrecedingAnnotatedFormulaeNext = ParentThatWasSkolemized;
//----Do a trusted Skolemization
                sprintf(FakeConjectureForASk,"fof(please_ASk,conjecture,please_ASk(%s,'%s',%s) ).",
SkolemSymbol,SkolemizedVariable,Options.GenerateEpsilonTerms ? "yes" : "no");
                FakeConjecture = ParseStringOfFormulae(FakeConjectureForASk,Signature,0,NULL);
//DEBUG printf("The fake conjecture is\n");PrintAnnotatedTSTPNode(stdout,FakeConjecture->AnnotatedFormula,tptp,0);
    
                strcpy(UserFileName,GetName(BeenSkolemized->AnnotatedFormula,NULL));
                strcat(UserFileName,"_ask");
                SystemOnTPTPResult = SystemOnTPTP(ProblemTypes,FakeConjecture->AnnotatedFormula,
DEFAULT_SKOLEMIZER,"Success",0,NULL,NULL,Options.TimeLimit,OutputPrefixForQuietness(Options),"",1,
FilesDirectory,UserFileName,OutputFileName,Options.UseLocalSoT);
//DEBUG strcpy(Command,"echo \"------------- ");
//DEBUG strcat(Command,OutputFileName);
//DEBUG strcat(Command," ------------\" ; cat ");
//DEBUG strcat(Command,OutputFileName);
//DEBUG strcat(Command," ; echo \"--------------------------------\"");
//DEBUG RunSystemCommand(Command);
//----Reset the types
                *PrecedingAnnotatedFormulaeNext = NULL;
//----Free the fake conjecture
                FreeAListNode(&FakeConjecture,Signature);
                if (SystemOnTPTPResult) {
                    QPRINTF(Options,2)
("SUCCESS: Trusted Skolemization done for '%s'\n",GetName(BeenSkolemized->AnnotatedFormula,NULL));
//----Trim the ASk output
                    strcpy(Command,"sed -i -e '1,/SZS output start/d' -e '/SZS output end/,$d' ");
                    strcat(Command,OutputFileName);
                    RunSystemCommand(Command);
                    if ((ASkReply = ParseFileOfFormulae(OutputFileName,NULL,Signature,0,NULL)) == 
NULL) {
                        QPRINTF(Options,1)("  ERROR: ASk output malformed\n");
                        OKSoFar = 0;
                    } else {
                        ASkAxiom = ASkReply;
                        while (ASkAxiom != NULL) {
//----Inside GDV I trust ASked axioms that are introduced as assumptions.
                            AddVerifiedTag(ASkAxiom->AnnotatedFormula,Signature,"ASked");
//DEBUG printf("The trusted skolemized formula is\n");PrintAnnotatedTSTPNode(stdout,ASkAxiom->AnnotatedFormula,tptp,0);
//----Collect up the epsilon terms
                            if (Options.GenerateEpsilonTerms &&
GetRole(ASkAxiom->AnnotatedFormula,NULL) == definition) {
                                AddListNode(AddEpsilonTermHere,NULL,ASkAxiom->AnnotatedFormula);
                                AddEpsilonTermHere = &((*AddEpsilonTermHere)->Next);
//----Collect up the Skolemised formulae, hook them in
                            } 
                            if (Options.GenerateSkolemizations &&
GetRole(ASkAxiom->AnnotatedFormula,NULL) == axiom) {
//----The type should be there from the untrusted proof
// GetRole(ASkAxiom->AnnotatedFormula,NULL) == type)) {
                                AddListNode(PointerToBeenSkolemized,BeenSkolemized,
ASkAxiom->AnnotatedFormula);
//----Move down to keep adding after the last
                                PointerToBeenSkolemized = &((*PointerToBeenSkolemized)->Next);
//----If it's the plain trusted Skolemization (epsilon term is a definition) add the new parent to
//----the untrusted Skolemized. The old parent is the existentially quantified formula that is not
//----needed for the verification, but I left it in. I could remove it.
                                if (!AddParentToInferredFormula(ASkAxiom->AnnotatedFormula,
BeenSkolemized->AnnotatedFormula,Signature)) {
                                    OKSoFar = 0;
                                } else {
//DEBUG printf("The untrusted skolemized with the new parent added is\n");PrintAnnotatedTSTPNode(stdout,BeenSkolemized->AnnotatedFormula,tptp,0);
                                }
                            }
                            ASkAxiom = ASkAxiom->Next;
                        }
                        FreeListOfAnnotatedFormulae(&ASkReply,Signature);
                    }
                } else {
                    QPRINTF(Options,1)("  ERROR: Trusted Skolemizer failed\n");
                    OKSoFar = 0;
                }
                FreeListOfAnnotatedFormulae(&ParentThatWasSkolemized,Signature);
            }
        }
        PointerToBeenSkolemized = &((*PointerToBeenSkolemized)->Next);
        BeenSkolemized = *PointerToBeenSkolemized;
    }
//----Free the types list
    FreeListOfAnnotatedFormulae(&ProblemTypes,Signature);
//----If temporary, delete it all recursively (why doesn't C have such a function?)
    if (!Options.KeepFiles) {
        EmptyAndDeleteDirectory(FilesDirectory);
    }
    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int StructuralCompletion(OptionsType * Options,LISTNODE * Head,SIGNATURE Signature,
LISTNODE * EpsilonTerms) {

    extern int GlobalInterrupted;
    int OKSoFar;
    LISTNODE SplitDefinitions;
    LISTNODE TargetDefinition;
    int NumberOfInstances;

    OKSoFar = 1;

//----Add trusted Skolemizations 
    if (Options->GenerateSkolemizations || Options->GenerateEpsilonTerms) {
        if (!AddTrustedSkolemizationAxioms(*Options,Head,Signature,EpsilonTerms)) {
            if (Options->Unacceptability > 1) {
                QPRINTF((*Options),2)(
"WARNING: Could not generate trusted Skolmizations, expect incomplete ESA Skolemization checks\n");
            } else {
                QPRINTF((*Options),2)(
"FAILURE: Could not generate trusted Skolmizations\n");
                OKSoFar = 0;
            }
        } else {
            QPRINTF((*Options),1)(
"SUCCESS: Generated trusted %s formulae\n",Options->GenerateSkolemizations ? "ASked" : "epsilon");
        }
//DEBUG printf("The epsilon terms are\n");PrintListOfAnnotatedTSTPNodes(stdout,Signature,*EpsilonTerms,tptp,1);fflush(stdout);
    } else {
        *EpsilonTerms = NULL;
    }
//----Add definitions for E's psuedo splitting if not expected
//----Hopefully this will be unnecessary in the future 
    if (OKSoFar && !GlobalInterrupted && OKSoFar && Options->GenerateDefinitions) {
        if (MakeESplitDefinitions(*Options,*Head,Signature,&SplitDefinitions)) {
//----Report only if there are some
            if (SplitDefinitions != NULL) {
                TargetDefinition = SplitDefinitions;
                while (TargetDefinition != NULL) {
                    AddListNode(Head,*Head,TargetDefinition->AnnotatedFormula);
                    TargetDefinition = TargetDefinition->Next;
                }
                QPRINTF((*Options),2)("SUCCESS: All esplits have had definitions added\n");
                FreeListOfAnnotatedFormulae(&SplitDefinitions,Signature);
            }
        } else {
            OKSoFar = 0;
        }
    }

//----Tag explicit splits
    if (!GlobalInterrupted && OKSoFar) {
        if (InsertExplicitSplitInfo((*Options),*Head,Signature,&NumberOfInstances)) {
//----Report only if there are some
            if (NumberOfInstances > 0) {
                QPRINTF((*Options),2)("SUCCESS: All splits have all children in place\n");
            }
        } else {
            OKSoFar = 0;
        }
    }

//----If a derivation extract, then remove leaf inference info 
    if (!GlobalInterrupted && OKSoFar && (*Options).DerivationExtract) {
        RemoveLeafInferenceInfo(Signature,*Head);
    }

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int AllParentsExist(OptionsType Options,LISTNODE Head,SIGNATURE Signature) {

    LISTNODE Target;
    int OKSoFar;
    char * AllParentNames;
    StringParts ParentNames = NULL;
    int NumberOfParents;
    String FormulaName;
    LISTNODE ParentList;
    int MissingParentIndex;

    OKSoFar = 1;

    Target = Head;
    while (OKSoFar && Target != NULL) {
//DEBUG printf("Looking at node\n"); PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,0);fflush(stdout);
        if (DerivedAnnotatedFormula(Target->AnnotatedFormula)) {
            GetName(Target->AnnotatedFormula,FormulaName);
//DEBUG printf("It is derived, and has name %s\n",FormulaName);fflush(stdout);
            AllParentNames = GetNodeParentNames(Target->AnnotatedFormula,0,NULL);
//DEBUG printf("The formula %s has parents %s\n",FormulaName,AllParentNames);fflush(stdout);
            FreeStringParts(&ParentNames);
            if ((NumberOfParents = Tokenize(AllParentNames,&ParentNames,"\n")) == 0) {
                QPRINTF(Options,1)("WARNING: '%s' is derived from no parents\n",FormulaName);
            }
//DEBUG printf("The formula %s has %d parents\n",FormulaName,NumberOfParents);fflush(stdout);
            if (GetNodesForNames(Head,ParentNames,NumberOfParents,&ParentList,&MissingParentIndex,
Signature)) {
//DEBUG printf("Found all the parents\n");fflush(stdout);
                FreeListOfAnnotatedFormulae(&ParentList,Signature);
            } else {
                QPRINTF(Options,2)("FAILURE: '%s' has a non-existent parent '%s'\n",FormulaName,
ParentNames[MissingParentIndex]);
                OKSoFar = 0;
            }
            Free((void **)&AllParentNames);
        }
        Target = Target->Next;
    }
    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int NewSymbolsAreNew(OptionsType Options,LISTNODE Head,SIGNATURE Signature) {

    TERM NewSymbolsList;
    SuperString NewSymbols;
    String NewSymbol;
    String SearchString;
    int Index;
    SIGNATURE ProblemSignature;
    LISTNODE ProblemHead;
    int OKSoFar;

//----Read in the problem again with a fresh signature to check global freshness
    if (!strcmp(Options.ProblemFileName,"")) {
        QPRINTF(Options,2)("WARNING: No problem file, new symbol verification is incomplete\n");
        ProblemSignature = NULL;
        ProblemHead = NULL;
    } else {
        ProblemSignature = NewSignatureWithTypes();
        if ((ProblemHead = ParseFileOfFormulae(Options.ProblemFileName,NULL,ProblemSignature,1,
NULL)) == NULL) {
            QPRINTF(Options,0)(
"  ERROR: Could not parse problem file %s\n",Options.ProblemFileName);
            exit(EXIT_FAILURE);
        }
        RemovedUnusedSymbols(ProblemSignature);
//DEBUG printf("The problem signature is\n");PrintSignature(Signature);
    }
//----Clean up symbols not used by problem or derivation

    strcpy(NewSymbols,"\n");

    OKSoFar = 1;
    while (OKSoFar && Head != NULL) {
//DEBUG printf("Looking at node\n"); PrintAnnotatedTSTPNode(stdout,Head->AnnotatedFormula,tptp,0);fflush(stdout);
//----Ignore the inserted ASked formulae
        if (strstr(GetName(Head->AnnotatedFormula,NULL),"_ASked") == NULL &&
(InferredAnnotatedFormula(Head->AnnotatedFormula) || 
 IntroducedAnnotatedFormula(Head->AnnotatedFormula)) &&
(NewSymbolsList = GetNewSymbolsList(Head->AnnotatedFormula,NULL)) != NULL) {
//----Check each new symbol is really new 
            for (Index = 0;OKSoFar && Index < NewSymbolsList->FlexibleArity;Index++) {
                strcpy(NewSymbol,GetSymbol(NewSymbolsList->Arguments[Index]));
//DEBUG printf("Check if ==%s== is new\n",NewSymbol);
//----Compare with symbols in problem signature
//----No problem signature (no problem file) means nothing to clash with
                if (ProblemSignature != NULL && (
IsSymbolInSignatureList(ProblemSignature->Functions,NewSymbol,-1,NULL) != NULL ||
IsSymbolInSignatureList(ProblemSignature->Predicates,NewSymbol,-1,NULL) != NULL ||
IsSymbolInSignatureList(ProblemSignature->Types,NewSymbol,-1,NULL) != NULL)) {
                    QPRINTF(Options,2)("FAILURE: '%s' has an existing (not new) symbol %s\n",
GetName(Head->AnnotatedFormula,NULL),NewSymbol);
                    OKSoFar = 0;
                } else {
//DEBUG printf("Not in problems, look in other new: ==%s==\n",NewSymbols);
//----Compare with other new symbols
                    strcpy(SearchString,"\n");
                    strcat(SearchString,NewSymbol);
                    strcat(SearchString,"\n");
                    if (strstr(NewSymbols,SearchString)) {
//DEBUG printf("%s is a not a new symbol, it is in %s\n",NewSymbol,NewSymbols);
                        QPRINTF(Options,2)("FAILURE: '%s' has a repeated new symbol %s\n",
GetName(Head->AnnotatedFormula,NULL),NewSymbol);
                        OKSoFar = 0;
                    } else {
//DEBUG printf("%s is a new symbol, it is not in %s\n",NewSymbol,NewSymbols);
                        strcat(NewSymbols,NewSymbol);
                        strcat(NewSymbols,"\n");
                    }
                }
            }
        }
        Head = Head->Next;
    }

    if (ProblemHead != NULL) {
        FreeListOfAnnotatedFormulae(&ProblemHead,ProblemSignature);
        FreeSignature(&ProblemSignature);
    }
    return(OKSoFar);
//----Now check again existing symbols in logical formulae, but this code if broken because it
//----fucks with the signature or something. See Examine.h
/*----
    char * FormulaeSymbolsUsage;
    char * FunctorUsageStartsHere;
    char * VariableUsageStartsHere;
    char * TypeUsageStartsHere;
    FormulaeSymbolsUsage = (char *)Malloc(sizeof(String));
    GetAnnotatedFormulaSymbolUsage(Head->AnnotatedFormula,&FormulaeSymbolsUsage,
&FunctorUsageStartsHere,&VariableUsageStartsHere,&TypeUsageStartsHere);
//DEBUG printf("The symbols in first logic are \n%s",FormulaeSymbolsUsage);
    Free((void **)&FormulaeSymbolsUsage);
----*/
    return(1);
}
//-------------------------------------------------------------------------------------------------
int CyclicTree(TREENODE TreeRoot) {

    int ParentIndex;

//DEBUG printf("check cycle at %s\n",GetName(TreeRoot->AnnotatedFormula,NULL));
//----If listnode already marked, we're done
    if (TreeRoot->Visited == 2) {
//DEBUG printf("already removed %s\n",FormulaName);
        return(0);
    }

//----If list node previous in chain, error
    if (TreeRoot->Visited == 1) {
//DEBUG printf("in a loop at %s\n",FormulaName);
        return(1);
    }

    TreeRoot->Visited = 1;
    for (ParentIndex = 0;ParentIndex < TreeRoot->NumberOfParents;ParentIndex++) {
        if (CyclicTree(TreeRoot->Parents[ParentIndex])) {
//DEBUG printf("more of loop at %s\n",FormulaName);
            return(1);
        }
    }

//----Mark the subtree as clear
//DEBUG printf("subtree clear at %s\n",FormulaName);
    TreeRoot->Visited = 2;
    return(0);
}
//-------------------------------------------------------------------------------------------------
int CyclicRootList(ROOTLIST RootListHead) {

    ROOTLIST OriginalHead;
 
    OriginalHead = RootListHead;
    ResetRootListVisited(RootListHead);
    while (RootListHead != NULL) {
        if (CyclicTree(RootListHead->TheTree)) {
            ResetRootListVisited(OriginalHead);
            return(1);
        }
        RootListHead = RootListHead->Next;
    }
    ResetRootListVisited(OriginalHead);
    return(0);
}
//-------------------------------------------------------------------------------------------------
int CountFalseRoots(OptionsType Options,ROOTLIST RootListHead,String GuiltyFormulaName) {

    String ProvedTag;
    int NumberOfFalseRoots;
    int FoundNonFalse;

    NumberOfFalseRoots = 0;
    FoundNonFalse = 0;
    strcpy(GuiltyFormulaName,"");
    while (RootListHead != NULL) {
//DEBUG printf("Look at root\n");PrintAnnotatedTSTPNode(stdout,RootListHead->TheTree->AnnotatedFormula,tptp,0);fflush(stdout);
        if (
// GetRole(RootListHead->TheTree->AnnotatedFormula,NULL) == plain && 
!FalseAnnotatedFormula(RootListHead->TheTree->AnnotatedFormula) &&
GetUsefulInfoTerm(RootListHead->TheTree->AnnotatedFormula,"proved_by_contradiction",1,ProvedTag) ==
NULL) {
            if (!FoundNonFalse) {
                GetName(RootListHead->TheTree->AnnotatedFormula,GuiltyFormulaName);
//DEBUG printf("It's a bad root %s\n",GuiltyFormulaName);
                FoundNonFalse = 1;
            }
        } else {
            NumberOfFalseRoots++;
        }
        RootListHead = RootListHead->Next;
    }
    if (FoundNonFalse) {
        return(-NumberOfFalseRoots);
    } else {
        return(NumberOfFalseRoots);
    }
}
//-------------------------------------------------------------------------------------------------
//----Check that all and only negated_conjectures inferred from a conjecture have status(cth)
int WellFormedConjectureRefutations(OptionsType Options,LISTNODE Head,String GuiltyFormulaName) {

    LISTNODE Target;
    char * AllParentNames;
    int NumberOfParents;
    StringParts ParentNames = NULL;
    int ParentNumber;
    ANNOTATEDFORMULA Parent;
    SZSResultType SZSResult;
    String FormulaStatus;
    StatusType FormulaRole;
    String InferenceRule;

    strcpy(GuiltyFormulaName,"");
    Target = Head;
    while (Target != NULL) {
//----Check all parents
        AllParentNames = GetNodeParentNames(Target->AnnotatedFormula,0,NULL);
        FreeStringParts(&ParentNames);
        NumberOfParents = Tokenize(AllParentNames,&ParentNames,"\n");
//DEBUG printf("CTH check\n"), PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,0); printf("It has %d parents:\n%s\n",NumberOfParents,AllParentNames); fflush(stdout);
//----If no parents, then it's OK
        if (NumberOfParents > 0) {
//----Make sure it has a status
            if (GetInferenceInfoTerm(Target->AnnotatedFormula,"status",FormulaStatus) != 
NULL) {
//----Get its combined status if it has any 
                SZSResult = GetSZSStatusForVerification(Options,Target->AnnotatedFormula,NULL);
//DEBUG printf("Formula %s has combined status %s\n",GetName(Target->AnnotatedFormula,NULL),SZSResultToString(SZSResult));
                FormulaRole = GetRole(Target->AnnotatedFormula,NULL);
                if (GetInferenceRule(Target->AnnotatedFormula,InferenceRule) == NULL) {
                    strcpy(InferenceRule,"none");
                }
//DEBUG printf("It has role %s and inference rule %s and status %s and %d parents\n",StatusToString(FormulaRole),InferenceRule,SZSResultToString(SZSResult),NumberOfParents);
                for (ParentNumber=0;ParentNumber < NumberOfParents;ParentNumber++) {
                    Parent = GetAnnotatedFormulaFromListByName(Head,ParentNames[ParentNumber]);
//DEBUG printf("Consider the parent %s with role %s\n",ParentNames[ParentNumber],StatusToString(GetRole(Parent,NULL))); PrintAnnotatedTSTPNode(stdout,Parent,tptp,0);fflush(stdout);
                    if (
//----Only the conjecture parent of a negated conjecture can be CTH
(SZSResult == CTH && 
 (FormulaRole != negated_conjecture || GetRole(Parent,NULL) != conjecture) &&
//----Allow for tableau lemma rule
 strcmp(InferenceRule,"lemma")) ||

//----Negated conjecture with a conjecture parent must have one parent and be CTH
(FormulaRole == negated_conjecture && GetRole(Parent,NULL) == conjecture && 
 (NumberOfParents > 1 || SZSResult != CTH)) ||

//----Only conjectures and negated conjectures can have conjecture parents
(FormulaRole != conjecture && FormulaRole != negated_conjecture && 
 GetRole(Parent,NULL) == conjecture) ||

//----A conjecture can have only no parents or conjecture parents
(FormulaRole == conjecture && NumberOfParents > 0 && GetRole(Parent,NULL) != conjecture)
                    ) {
                        GetName(Target->AnnotatedFormula,GuiltyFormulaName);
                        Free((void **)&AllParentNames);
                        return(0);
                    }
                }
            }
        }
        Free((void **)&AllParentNames);
        Target = Target->Next;
    }
    return(1);
}
//-------------------------------------------------------------------------------------------------
int NoRootWithAssumptions(OptionsType Options,ROOTLIST RootListHead) {

    TERM AssumptionsTerm;
    String AssumptionsList;

    while (RootListHead != NULL) {
        if ((AssumptionsTerm = GetInferenceInfoTERM(RootListHead->TheTree->AnnotatedFormula,
"assumptions")) != NULL && GetArity(AssumptionsTerm) == 1 &&
LooksLikeAList(AssumptionsTerm->Arguments[0],1,-1)) {
            PrintStringTSTPTerm(AssumptionsList,tptp_fof,AssumptionsTerm->Arguments[0],0,0,1);
            QPRINTF((Options),2)("FAILURE: Assumptions %s left in root of derivation %s\n",
AssumptionsList,GetName(RootListHead->TheTree->AnnotatedFormula,NULL));
            return(0);
        }
        RootListHead = RootListHead->Next;
    }
    return(1);
}
//-------------------------------------------------------------------------------------------------
char * GetParentsAssumptions(OptionsType Options,ANNOTATEDFORMULA AnnotatedFormula,
LISTNODE Head,SIGNATURE Signature) {

    LISTNODE Parents;
    LISTNODE Target;
    char * Assumptions;
    int AssumptionsLength;
    TERM TargetAssumptionsTerm;
    char * TargetAssumptions;

    GetNodeParentList(AnnotatedFormula,Head,&Parents,Signature);
    MakeBuffer(&Assumptions,&AssumptionsLength);
//----Each assumption preceded by a comma
    ExtendString(&Assumptions,",",&AssumptionsLength);
    Target = Parents;
    while (Target != NULL) {
//DEBUG printf("Looking at parent ...\n");
//DEBUG PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,1);
        if (GetRole(Target->AnnotatedFormula,NULL) == assumption) {
//DEBUG printf("This parent is an assumption\n");
            ExtendString(&Assumptions,GetName(Target->AnnotatedFormula,NULL),&AssumptionsLength);
            ExtendString(&Assumptions,",",&AssumptionsLength);
        } else {
//DEBUG printf("This parent is not an assumption\n");
            if ((TargetAssumptionsTerm = GetInferenceInfoTERM(Target->AnnotatedFormula,
"assumptions")) != NULL) {
                if ((TargetAssumptions = ExtractAssumptionsList(TargetAssumptionsTerm)) != NULL) {
//DEBUG printf("The TargetAssumptions are %s\n",TargetAssumptions);
                    ExtendString(&Assumptions,TargetAssumptions,
&AssumptionsLength);
                    Free((void **)&TargetAssumptions);
                } else {
//DEBUG printf("Empty TargetAssumptions\n");
                }
            } else {
//DEBUG printf("No assumptions term\n");
            }
        }
        Target = Target->Next;
    } 
    FreeListOfAnnotatedFormulae(&Parents,Signature);

//----Check if any assumptions found
    if (strlen(Assumptions) == 1) {
        Free((void **)&Assumptions);
    }
    return(Assumptions);
}
//-------------------------------------------------------------------------------------------------
int FormulaAssumptionsPropagated(OptionsType Options,ANNOTATEDFORMULA AnnotatedFormula,
LISTNODE Head,SIGNATURE Signature) {

    char * ParentsAssumptions;
    char * DischargedNames;
    TERM DischargeList;
    StringParts RemoveNames = NULL;
    int NumberOfNamesToRemove;
    int Index;
    String FindThis;
    char * RemovePosition;
    char * NextComma;
    TERM FormulaAssumptionsTerm;
    char * FormulaAssumptions;
    int OKSoFar;

//----Get parents assumptions
//DEBUG printf("----------- Looking at ...\n"); PrintAnnotatedTSTPNode(stdout,AnnotatedFormula,tptp,1);
    ParentsAssumptions = GetParentsAssumptions(Options,AnnotatedFormula,Head,Signature);
//DEBUG printf("All parents' assumptions are ==%s==\n",ParentsAssumptions);

    if ((FormulaAssumptionsTerm = GetInferenceInfoTERM(AnnotatedFormula,"assumptions")) != NULL) {
        FormulaAssumptions = ExtractAssumptionsList(FormulaAssumptionsTerm);
//DEBUG printf("FormulaAssumptions are %s\n",FormulaAssumptions);
    } else {
//DEBUG printf("The formula has no assumptions\n");
        FormulaAssumptions = NULL;
    }

//----Remove discharged and remaining assumptions from parents list. Must be empty when done. This 
//----means duplicate assumptions are all discharged by one discharge. If you meant to leave some 
//----in then the remaining ones in the formula are equivalent to newly (unnecessarily) added
//----assumptions.
    if (ParentsAssumptions == NULL) {
        DischargedNames = NULL;
        if (FormulaAssumptions != NULL) {
            QPRINTF(Options,1)(
"WARNING: %s might have extra introduced assumptions\n",GetName(AnnotatedFormula,NULL));
        }
        OKSoFar = 1;
    } else {
//----Remove discharged assumptions 
        DischargedNames = GetDischargedNames(AnnotatedFormula,&DischargeList);
//DEBUG printf("DischargedNames is %s\n",DischargedNames);
        FreeStringParts(&RemoveNames);
        NumberOfNamesToRemove = Tokenize(DischargedNames,&RemoveNames,",");
//DEBUG printf("there are %d discharge names\n",NumberOfNamesToRemove);
        for (Index = 0;Index < NumberOfNamesToRemove;Index++) {
            strcpy(FindThis,",");
            strcat(FindThis,RemoveNames[Index]);
            strcat(FindThis,",");
//----Remove all instances
            while ((RemovePosition = strstr(ParentsAssumptions,FindThis)) != NULL) {
                NextComma = strchr(RemovePosition+1,',');
                memmove(RemovePosition,NextComma,strlen(NextComma)+1);
            }
        }
//DEBUG printf("after removing discharged assumptions %s\n",ParentsAssumptions);

//----Remove formula assumptions
        FreeStringParts(&RemoveNames);
        NumberOfNamesToRemove = Tokenize(FormulaAssumptions,&RemoveNames,",");
        for (Index = 0;Index < NumberOfNamesToRemove;Index++) {
            strcpy(FindThis,",");
            strcat(FindThis,RemoveNames[Index]);
            strcat(FindThis,",");
//----Remove all instances
            while ((RemovePosition = strstr(ParentsAssumptions,FindThis)) != NULL) {
                NextComma = strchr(RemovePosition+1,',');
                memmove(RemovePosition,NextComma,strlen(NextComma)+1);
            }
        }
//DEBUG printf("after removing formula assumptions %s\n",ParentsAssumptions);
//----Should be only a comma left
        OKSoFar = !strcmp(ParentsAssumptions,",");
    }

    if (DischargedNames != NULL) {
        Free((void **)&DischargedNames);
    }
    if (FormulaAssumptions != NULL) {
        Free((void **)&FormulaAssumptions);
    }
    if (ParentsAssumptions != NULL) {
        Free((void **)&ParentsAssumptions);
    }
    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int AssumptionsPropagated(OptionsType Options,LISTNODE Head,SIGNATURE Signature,
int * NumberOfInstances) {

    LISTNODE Target;

    Target = Head;
    *NumberOfInstances = 0;
    while (Target != NULL) {
        if (!FormulaAssumptionsPropagated(Options,Target->AnnotatedFormula,Head,Signature)) {
            QPRINTF((Options),2)("FAILURE: Assumptions not propagated in %s\n",
GetName(Target->AnnotatedFormula,NULL));
            return(0);
        }
        (*NumberOfInstances)++;
        Target = Target->Next;
    }
    return(1);
}
//-------------------------------------------------------------------------------------------------
//----Must replace this by stuff from Tree.c
int IsAncestor(LISTNODE Head,ANNOTATEDFORMULA Ancestor,ANNOTATEDFORMULA Descendant,
int THMNodesOnly) {

    String AncestorName;
    char * AllParentNames;
    int NumberOfParents;
    StringParts ParentNames = NULL;
    int ParentNumber;
    ANNOTATEDFORMULA Parent;
    String DescendantName;
    String ParentStatus;

    GetName(Ancestor,AncestorName);
    GetName(Descendant,DescendantName);
    AllParentNames = GetNodeParentNames(Descendant,0,NULL);
    FreeStringParts(&ParentNames);
    NumberOfParents = Tokenize(AllParentNames,&ParentNames,"\n");
    for (ParentNumber=0;ParentNumber < NumberOfParents;ParentNumber++) {
        if (!strcmp(AncestorName,ParentNames[ParentNumber])) {
            Free((void **)&AllParentNames);
            return(1);
        } else {
            Parent = GetAnnotatedFormulaFromListByName(Head,
ParentNames[ParentNumber]);
            if ((!THMNodesOnly || 
(GetInferenceInfoTerm(Parent,"status",ParentStatus) != NULL && 
!strcmp(ParentStatus,"status(thm)"))) && IsAncestor(Head,Ancestor,Parent,THMNodesOnly)) {
                Free((void **)&AllParentNames);
                return(1);
            }
        }
    }
    Free((void **)&AllParentNames);
    return(0);
}
//-------------------------------------------------------------------------------------------------
TREENODE DoAnnotatedFormulaInTreeTHM(TREENODE ATree,ANNOTATEDFORMULA LookingForThis,
int THMNodesOnly) {

    int ParentIndex;
    TREENODE AncestorNode;
    String ParentStatus;

    if (ATree != NULL) {
        if (!ATree->Visited) {
//----Must mark visited here because of the return in the middle, which
//----might leave it unmarked, and therefore the reset does not go up.
            ATree->Visited = 1;
//----Is this the one?
            if (ATree->AnnotatedFormula == LookingForThis) {
                return(ATree);
            } else {
//----Look in subtrees subject to THM veto
                if (!THMNodesOnly || (GetInferenceInfoTerm(ATree->AnnotatedFormula,"status",
ParentStatus) != NULL && !strcmp(ParentStatus,"status(thm)"))) {
                    for (ParentIndex = 0; ParentIndex < ATree->NumberOfParents; ParentIndex++) {
                        if ((AncestorNode = DoAnnotatedFormulaInTreeTHM(ATree->
Parents[ParentIndex],LookingForThis,THMNodesOnly)) != NULL) {
                            return(AncestorNode);
                        }
                    }
                }
            }
        } else {
            return(NULL);
        }
    }

    return(NULL);
}
//-------------------------------------------------------------------------------------------------
TREENODE AnnotatedFormulaInTreeTHM(TREENODE ATree,ANNOTATEDFORMULA LookingForThis,
int THMNodesOnly) {

    TREENODE TreeNodeFound;

    ResetTreeVisited(ATree);
    TreeNodeFound = DoAnnotatedFormulaInTreeTHM(ATree,LookingForThis,THMNodesOnly);
    ResetTreeVisited(ATree);
    return(TreeNodeFound);
}
//-------------------------------------------------------------------------------------------------
TREENODE AnnotatedFormulaInTreesTHM(ROOTLIST RootListHead,ANNOTATEDFORMULA
LookingForThis,int THMNodesOnly) {

    TREENODE TreeNode;

    while (RootListHead != NULL) {
        if ((TreeNode = AnnotatedFormulaInTreeTHM(RootListHead->TheTree,LookingForThis,
THMNodesOnly)) != NULL) {
            return(TreeNode);
        } else {
            RootListHead = RootListHead->Next;
        }
    }
    return(NULL);
}
//-------------------------------------------------------------------------------------------------
//----Check that if a node that is not false has two parents one of which is false, then the 
//----second is an ancestor of the false. 
int WellFormedSplitRefutations(OptionsType Options,LISTNODE Head,SIGNATURE Signature,
int * NumberOfProofsByContradiction) {

    LISTNODE Target;
    int OKSoFar;
    String FormulaName;
    char * AllParentNames;
    int NumberOfParents;
    StringParts ParentNames = NULL;
    ANNOTATEDFORMULA FalseParent;
    ANNOTATEDFORMULA AncestorParent;
    ANNOTATEDFORMULA SwapParent;
    char * AncestorName;
    String ProcessedTag;

    OKSoFar = 1;
    *NumberOfProofsByContradiction = 0;
    Target = Head;
    while (OKSoFar && Target != NULL) {
        if (!FalseAnnotatedFormula(Target->AnnotatedFormula)) {
            GetName(Target->AnnotatedFormula,FormulaName);
            AllParentNames = GetNodeParentNames(Target->AnnotatedFormula,0,NULL);
            FreeStringParts(&ParentNames);
            NumberOfParents = Tokenize(AllParentNames,&ParentNames,"\n");
            if (NumberOfParents == 2) {
                FalseParent = GetAnnotatedFormulaFromListByName(Head,ParentNames[0]);
                AncestorParent = GetAnnotatedFormulaFromListByName(Head,ParentNames[1]);
                if (FalseAnnotatedFormula(FalseParent)) {
                    AncestorName = ParentNames[1];
                } else if (FalseAnnotatedFormula(AncestorParent)) {
                    SwapParent = FalseParent;
                    FalseParent = AncestorParent;
                    AncestorParent = SwapParent;
                    AncestorName = ParentNames[0];
                } else {
                    FalseParent = NULL;
                }
                if (FalseParent != NULL) {
//----Shit, must allow non thm inferences in this trail due to splits.
//----This PbC is still unclear of course.
                    if (!IsAncestor(Head,AncestorParent,FalseParent,0)) {
                        QPRINTF(Options,2)(
"FAILURE: %s has a badly formed proof by contradiction\n",FormulaName);
                        OKSoFar = 0;
                    } else {
                        (*NumberOfProofsByContradiction)++;
                        sprintf(ProcessedTag,"proved_by_contradiction(%s)",AncestorName);
                        AddUsefulInformationToAnnotatedFormula(Target->AnnotatedFormula,Signature,
ProcessedTag);
                    }
                }
            }
            Free((void **)&AllParentNames);
        }
        Target = Target->Next;
    }

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int ExplicitSplitsIndependent(OptionsType Options,LISTNODE Head,SIGNATURE Signature,
ROOTLIST RootListHead,int * NumberOfExplicitSplits) {

    int OKSoFar;
    LISTNODE Target;
    ROOTLIST InnerTarget;
    String FormulaName;
    int OccurenceNumber;
    String UsefulInfo;
    StringParts SplitChildrenNames = NULL;
    ANNOTATEDFORMULA SplitChild1;
    ANNOTATEDFORMULA SplitChild2;
    int NumberOfSplitChildren;
    int SplitIndex1;
    int SplitIndex2;
    String InnerName;
    TREENODE DerivationRoot;
    ROOTLIST FalseList;
    TERM JoinRecord;

    DerivationRoot = GetFalseRootNode(RootListHead);
    FalseList = GetFalseNodes(RootListHead,Head);
    OKSoFar = 1;
    *NumberOfExplicitSplits = 0;
    Target = Head;
    while (OKSoFar && Target != NULL) {
        OccurenceNumber = 1;
//----Look for explicitly split formulae. A formula may be split multiple times.
        while (GetUsefulInfoTerm(Target->AnnotatedFormula,"explicit_split_to",OccurenceNumber,
UsefulInfo) != NULL) {
            OccurenceNumber++;
            GetName(Target->AnnotatedFormula,FormulaName);
            (*NumberOfExplicitSplits)++;
            ExtractTermArguments(UsefulInfo);
            FreeStringParts(&SplitChildrenNames);
            if ((NumberOfSplitChildren = Tokenize(UsefulInfo,&SplitChildrenNames,",")) < 2) {
                CodingError("Wrong number of split children");
            }
            
            for (SplitIndex1=0;SplitIndex1<NumberOfSplitChildren-1;SplitIndex1++) {
                SplitChild1 = GetAnnotatedFormulaFromListByName(Head,
SplitChildrenNames[SplitIndex1]);
                for (SplitIndex2=SplitIndex1+1; SplitIndex2<NumberOfSplitChildren;SplitIndex2++) {
                    SplitChild2 = GetAnnotatedFormulaFromListByName(Head,
SplitChildrenNames[SplitIndex2]);
//----No formula may have both split children as an ancestor. Check all roots.
                    InnerTarget = RootListHead;
                    while (OKSoFar && InnerTarget != NULL) {
//----Joined splis are OK
                        if (((JoinRecord = GetInferenceInfoTERM(
InnerTarget->TheTree->AnnotatedFormula,"__inference_rule__")) == NULL ||
GetArity(JoinRecord) != 2 ||
strcmp(GetSymbol(JoinRecord->Arguments[0]),"join")) &&
//----But otherwise check for this pair of split children 
AnnotatedFormulaInTreeTHM(InnerTarget->TheTree,SplitChild1,0) != NULL && 
AnnotatedFormulaInTreeTHM(InnerTarget->TheTree,SplitChild2,0) != NULL) {
                            OKSoFar = 0;
                            QPRINTF(Options,2)(
"FAILURE: %s has both split siblings %s and %s as ancestors\n",
GetName(InnerTarget->TheTree->AnnotatedFormula,InnerName),
SplitChildrenNames[SplitIndex1],SplitChildrenNames[SplitIndex2]);
                        }
                        InnerTarget = InnerTarget->Next;
                    }
//----If child is an ancestor of the refutation node, not going through non-thm
//----Both sides must have a false descendant
                    if (OKSoFar && Options.CheckRefutation &&
((AnnotatedFormulaInTreeTHM(DerivationRoot,SplitChild1,1) != NULL &&
AnnotatedFormulaInTreesTHM(FalseList,SplitChild2,1) == NULL) ||
(AnnotatedFormulaInTreeTHM(DerivationRoot,SplitChild2,1) != NULL && 
AnnotatedFormulaInTreesTHM(FalseList,SplitChild1,1) == NULL))) {
                        OKSoFar = 0;
                        QPRINTF(Options,2)(
"FAILURE: One of the split siblings %s and %s is not refuted\n",
SplitChildrenNames[0],SplitChildrenNames[1]);
                    }
                }
            }
        }
        Target = Target->Next;
    }

    FreeRootList(&FalseList,0,Signature);
    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
//----By here it is known to be an introduced(definition,...). Check the role and format of the
//----supplied useful information.
int IsCorrectlySpecifiedDefinition(ANNOTATEDFORMULA PossibleDefinition,String SymbolDefined) {

    TERM NewSymbolsList;

//DEBUG printf("Check if this is a definition\n");PrintAnnotatedTSTPNode(stdout,PossibleDefinition,tptp,1);
    strcpy(SymbolDefined,"");
//----Check there is a list of new symbols
    if (GetRole(PossibleDefinition,NULL) == definition) {
//DEBUG printf("Yes it is a definition\n");
        if ((NewSymbolsList = GetNewSymbolsList(PossibleDefinition,"definition")) != NULL &&
NewSymbolsList->FlexibleArity == 1) {
//DEBUG printf("That does define one new symbol %s\n",GetSymbol(NewSymbolsList->Arguments[0]));
            strcpy(SymbolDefined,GetSymbol(NewSymbolsList->Arguments[0]));
            return(1);
        } else {
//DEBUG printf("That does not define one new symbol\n");
        }
    } else {
//DEBUG printf("That does not have the definition role\n");
    }
    return(0);
}
//-------------------------------------------------------------------------------------------------
//----Check for a standard function or predicate symbol definition. Return the new symbol in
//----DefinedSymbol. By here we know it IsCorrectlySpecifiedDefinition.
int IsSymbolDefinition(ANNOTATEDFORMULA PossibleAnnotatedDefn,String DefinedSymbol) {

    FORMULA PossibleDefn;
    char * NewSymbol;
    char * PutUsageHere;
    char * FunctorUsageStartsHere;
    char * VariableUsageStartsHere;
    char * TypeUsageStartsHere;
    SuperString AllUsage;
    String MustFindUsage;

//DEBUG printf("Checking the symbol %s\n",DefinedSymbol);
    PossibleDefn = PossibleAnnotatedDefn->
AnnotatedFormulaUnion.AnnotatedTSTPFormula.FormulaWithVariables->Formula;
//----Remove any outer universal quantification
    while (PossibleDefn->Type == quantified && 
PossibleDefn->FormulaUnion.QuantifiedFormula.Quantifier == universal) {
        PossibleDefn = PossibleDefn->FormulaUnion.QuantifiedFormula.Formula;
    }
//----Extract the new symbol
    NewSymbol = NULL;
//----TFF <=> and = are binary formulae
//DEBUG printf("The type is %s\n",FormulaTypeToString(PossibleDefn->Type));
    if (
PossibleDefn->Type == binary && 
(PossibleDefn->FormulaUnion.BinaryFormula.Connective == equivalence ||
 PossibleDefn->FormulaUnion.BinaryFormula.Connective == implication ||
 PossibleDefn->FormulaUnion.BinaryFormula.Connective == reverseimplication ||
 PossibleDefn->FormulaUnion.BinaryFormula.Connective == equation)) {
//DEBUG printf("It's a binary equivalence or equation\n");
        PossibleDefn = PossibleDefn->FormulaUnion.BinaryFormula.LHS;
//----Definition of negated things
        if (PossibleDefn->Type == unary && 
PossibleDefn->FormulaUnion.UnaryFormula.Connective == negation) {
            PossibleDefn = PossibleDefn->FormulaUnion.UnaryFormula.Formula;
        }
//----Hopefully down at an atom now
        if (PossibleDefn->Type == atom) {
            NewSymbol = GetSymbol(PossibleDefn->FormulaUnion.Atom);
//----Could be an application in THF
        } else {
            while (PossibleDefn->Type == binary && 
PossibleDefn->FormulaUnion.BinaryFormula.Connective == application) {
//DEBUG printf("Going left in an application\n");
                PossibleDefn = PossibleDefn->FormulaUnion.BinaryFormula.LHS;
            }
//DEBUG printf("Stopped going left at a %s\n",FormulaTypeToString(PossibleDefn->Type));
            if (PossibleDefn->Type == atom) {
                NewSymbol = GetSymbol(PossibleDefn->FormulaUnion.Atom);
            }
        }
    } else {
//DEBUG printf("The PossibleDefn->FormulaUnion.Atom->Type = %s\n",TermTypeToString(PossibleDefn->FormulaUnion.Atom->Type));
//----Hopfully an equality
        if (PossibleDefn->Type == atom && 
!strcmp(GetSymbol(PossibleDefn->FormulaUnion.Atom),"=") && 
(// PossibleDefn->FormulaUnion.Atom->Type == function ||
 PossibleDefn->FormulaUnion.Atom->Type == atom_as_term) ) {
            NewSymbol = GetSymbol(PossibleDefn->FormulaUnion.Atom->Arguments[0]);
        }
    }
//DEBUG printf("The new symbol in the definition is %s\n",NewSymbol);
    if (NewSymbol != NULL) {
        if (!strcmp(NewSymbol,DefinedSymbol)) {
//----Check the new symbol occurs only once (on the LHS)
            PutUsageHere = (char *)Malloc(sizeof(String));
            PutUsageHere = GetAnnotatedFormulaSymbolUsage(PossibleAnnotatedDefn,&PutUsageHere,
&FunctorUsageStartsHere,&VariableUsageStartsHere,&TypeUsageStartsHere);
//DEBUG printf("The usage is %s\n",PutUsageHere);fflush(stdout);
//DEBUG printf("The usage -------\n");fflush(stdout);
            strcpy(AllUsage,"\n");
            strcat(AllUsage,PutUsageHere);
            Free((void **)&PutUsageHere);
            sprintf(MustFindUsage,"\n%s/%d/1\n",NewSymbol,
GetArity(PossibleDefn->FormulaUnion.Atom));
//DEBUG printf("Expect to find%sin%s",MustFindUsage,AllUsage);
//----Got what we expected
            if (strstr(AllUsage,MustFindUsage) != NULL) {
                return(1);
            } else {
//----Circular or something
                return(0);
            }
        } else {
//----Clash with expected.
            return(-1);
        }
    } else {
        return(0);
    }
}
//-------------------------------------------------------------------------------------------------
void GetProvedAnnotatedFormula(OptionsType * Options,LISTNODE Head,LISTNODE ProblemHead,
ANNOTATEDFORMULA RootAnnotatedFormula,ANNOTATEDFORMULA * ProvedAnnotatedFormula,
SIGNATURE Signature) {

    extern int GlobalInterrupted;
    LISTNODE ProblemConjectures;

//----Get the problem conjecture, or derivation conjecture, if one exists. No check (yet).
    if ((ProblemConjectures = GetListOfAnnotatedFormulaeWithRole(Head,conjecture,
Signature)) != NULL || (ProblemConjectures = GetListOfAnnotatedFormulaeWithRole(ProblemHead,
conjecture,Signature)) != NULL) {
        *ProvedAnnotatedFormula = ProblemConjectures->AnnotatedFormula;
        QPRINTF((*Options),2)(" NOTICE: Took the conjecture %s as the proved formula\n",
GetName(*ProvedAnnotatedFormula,NULL));
        FreeListOfAnnotatedFormulae(&ProblemConjectures,Signature);
    } else if ((ProblemConjectures = GetListOfAnnotatedFormulaeWithRole(Head,negated_conjecture,
Signature)) != NULL) {
        *ProvedAnnotatedFormula = ProblemConjectures->AnnotatedFormula;
        QPRINTF((*Options),2)(
" NOTICE: Took the negated conjecture %s as the proved formula\n",
GetName(*ProvedAnnotatedFormula,NULL));
        FreeListOfAnnotatedFormulae(&ProblemConjectures,Signature);
    } else {
        *ProvedAnnotatedFormula = RootAnnotatedFormula;
        QPRINTF((*Options),2)(
" NOTICE: Took the derivation root %s as the proved formula\n",
GetName(*ProvedAnnotatedFormula,NULL));
    }

    if (FalseAnnotatedFormula(RootAnnotatedFormula)) {
        if (GetRole(*ProvedAnnotatedFormula,NULL) == conjecture) {
            Options->ProofType = FOFAxCNC;
        } else if (GetRole(*ProvedAnnotatedFormula,NULL) == negated_conjecture) {
            Options->ProofType = CNFAxNC;
        } else {
            Options->ProofType = UNSAx;
        }
    } else {
        Options->ProofType = DERAxC;
    }
}
//-------------------------------------------------------------------------------------------------
int StructuralVerification(OptionsType * Options,LISTNODE Head,LISTNODE ProblemHead,
ROOTLIST * RootListHead,ANNOTATEDFORMULA * RootAnnotatedFormula,SIGNATURE Signature) {

    extern int GlobalInterrupted;
    extern int GlobalNotVerifiedSteps;
    int OKSoFar;
    int NumberOfInstances;
    ROOTLIST RootListIterator;
    int NumberOfFalseRoots;
    String GuiltyFormulaName;

    OKSoFar = 1;

//----Check formulae are uniquely named
    if (!GlobalInterrupted && OKSoFar) {
        if (UniquelyNamed(Head,GuiltyFormulaName)) {
            QPRINTF((*Options),2)("SUCCESS: Derivation has unique formula names\n");
        } else {
            QPRINTF((*Options),2)("FAILURE: Derivation has duplicate formula name %s\n",
GuiltyFormulaName);
//DEBUG PrintListOfAnnotatedTSTPNodes(stdout,Signature,Head,tptp,1);
            OKSoFar = 0;
        }
    }
    fflush(stdout);

//----Check that all parents of all inferred formulae exist
    if (!GlobalInterrupted && OKSoFar) {
        if (AllParentsExist(*Options,Head,Signature)) {
            QPRINTF((*Options),2)(
"SUCCESS: All derived formulae have parents and inference information\n");
        } else {
            OKSoFar = 0;
        }
    }
    fflush(stdout);

//----Check that new_symbols really are new
    if (!GlobalInterrupted && OKSoFar) {
        if (NewSymbolsAreNew(*Options,Head,Signature)) {
            QPRINTF((*Options),2)("SUCCESS: All new_symbols are really new\n");
        } else {
            OKSoFar = 0;
        }
    }
    fflush(stdout);

//----Build the derivation tree, and extract first false root annotated formula
    if (!GlobalInterrupted && OKSoFar) {
        *RootAnnotatedFormula = NULL;
        *RootListHead = NULL;
        if ((*RootListHead = BuildRootList(Head,Signature)) == NULL) {
            QPRINTF((*Options),2)("FAILURE: Cannot extract rooted proof trees\n");
            OKSoFar = 0;
        } else {
            RootListIterator = *RootListHead;
            while (*RootAnnotatedFormula == NULL && RootListIterator != NULL) {
                if (FalseAnnotatedFormula(RootListIterator->TheTree->AnnotatedFormula)) {
                    *RootAnnotatedFormula = RootListIterator->TheTree->AnnotatedFormula;
                    QPRINTF((*Options),2)(
" NOTICE: Took the first false root '%s' as the single derivation root\n",
GetName(*RootAnnotatedFormula,NULL));
                } else {
                    RootListIterator = RootListIterator->Next;
                }
            }
//----If no false root found, take the first root
            if (*RootAnnotatedFormula == NULL) {
                *RootAnnotatedFormula = (*RootListHead)->TheTree->AnnotatedFormula;
                QPRINTF((*Options),2)(
"WARNING: Took the first (not false) root '%s' as the single derivation root\n",
GetName(*RootAnnotatedFormula,NULL));
            }
        }
    }
    fflush(stdout);

//----Check that the derivation is acyclic
    if (!GlobalInterrupted && OKSoFar) {
        if (!CyclicRootList(*RootListHead)) {
            QPRINTF((*Options),2)("SUCCESS: Derivation is acyclic\n");
        } else {
            QPRINTF((*Options),2)("FAILURE: Derivation is cyclic\n");
            OKSoFar = 0;
        }
    }
    fflush(stdout);

    if (Options->CheckRefutation) {
//----Check splits are closed correctly, even if lemmas are inferred.
        if (!GlobalInterrupted && OKSoFar) {
            if (WellFormedSplitRefutations(*Options,Head,Signature,&NumberOfInstances)) {
//----Report only if there are some
                if (NumberOfInstances > 0) {
                    QPRINTF((*Options),2)(
"SUCCESS: Derivation has well formed proofs by contradiction\n");
                }
            } else {
                OKSoFar = 0;
            }
        }

        if (!GlobalInterrupted && OKSoFar && Options->CheckRefutation) {
//----Count false roots. Positive means all roots are false. 0 means none. Negatve means not all,
//----with abs being number false.
            NumberOfFalseRoots = CountFalseRoots(*Options,*RootListHead,GuiltyFormulaName);
            if (NumberOfFalseRoots > 0) {
                QPRINTF((*Options),2)("SUCCESS: Derivation looks like a refutation\n");
            } else if (NumberOfFalseRoots < 0 && Options->Unacceptability > 0) {
                QPRINTF((*Options),2)(
"WARNING: Refutation has non-false root '%s'\n",GuiltyFormulaName);
            } else { //----0
                QPRINTF((*Options),2)(
"FAILURE: Derivation is not a refutation because %s is not false\n",GuiltyFormulaName);
                OKSoFar = 0;
            }
            fflush(stdout);
        }

        if (!GlobalInterrupted && OKSoFar) {
            if (WellFormedConjectureRefutations(*Options,Head,GuiltyFormulaName)) {
                if (strcmp(GuiltyFormulaName,"")) {
                    QPRINTF((*Options),2)
("SUCCESS: All negated conjectures are leaves or CTH from a conjecture\n");
                }
            } else {
                QPRINTF((*Options),2)
("FAILURE: '%s' has an illegal relationship with its (non-)conjecture parent\n",
GuiltyFormulaName);
                OKSoFar = 0;
            }
            fflush(stdout);
        }
    }
    fflush(stdout);

//----Check that assumptions are propagated properly to discharge
    if (!GlobalInterrupted && OKSoFar) {
        if (AssumptionsPropagated(*Options,Head,Signature,&NumberOfInstances)) {
//----Report only if there are some
            if (NumberOfInstances > 0) {
                QPRINTF((*Options),2)("SUCCESS: Assumptions are propagated\n");
            }
        } else {
            OKSoFar = 0;
        }
    }
    fflush(stdout);

//----Check that roots have no assumptions
    if (!GlobalInterrupted && OKSoFar && !Options->DerivationExtract) {
        if (NoRootWithAssumptions(*Options,*RootListHead)) {
            QPRINTF((*Options),2)("SUCCESS: Assumptions are discharged\n");
        } else {
            OKSoFar = 0;
        }
    }
    fflush(stdout);

//----Check that explicit splits are independent
    if (!GlobalInterrupted && OKSoFar) {
        if (Options->NoExpensiveChecks) {
            QPRINTF((*Options),2)(
"WARNING: Suppressed expensive check of explicit splits\n");
        } else if (ExplicitSplitsIndependent(*Options,Head,Signature,*RootListHead,
&NumberOfInstances)) {
//----Report only if there are some
            if (NumberOfInstances > 0) {
                QPRINTF((*Options),2)(
"SUCCESS: All explicit splits are independent and refuted\n");
            }
        } else {
            OKSoFar = 0;
        }
    }
    fflush(stdout);

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
void GetSplitDefinitionNames(OptionsType Options,LISTNODE Head,ANNOTATEDFORMULA AnnotatedFormula,
String SplitDefinitionNames) {

    String UsefulInfo;
    int NumberOfSiblings;
    StringParts SiblingNames = NULL;
    int SiblingNumber;
    String SiblingInfo;

    strcpy(SplitDefinitionNames,"");
//----Get the list of split offspring
    if (GetUsefulInfoTerm(AnnotatedFormula,"psuedo_split_to",1,UsefulInfo) == NULL) {
        CodingError("Missing psuedo_split_to term");
    }
    ExtractTermArguments(UsefulInfo);
    FreeStringParts(&SiblingNames);
    NumberOfSiblings = Tokenize(UsefulInfo,&SiblingNames,",");
//----For each offspring, if it has an esplit defn, get the name
    for (SiblingNumber = 0;SiblingNumber < NumberOfSiblings;SiblingNumber++) {
        if (GetUsefulInfoTerm(GetAnnotatedFormulaFromListByName(Head,SiblingNames[SiblingNumber]),
"esplit_defn",1,SiblingInfo) != NULL) {
            ExtractTermArguments(SiblingInfo);
            strcat(SplitDefinitionNames,SiblingInfo);
            strcat(SplitDefinitionNames,"\n");
        }
    }
}
//-------------------------------------------------------------------------------------------------
LISTNODE GetListOfLeaves(OptionsType Options,LISTNODE Head) {

    LISTNODE Leaves;
    LISTNODE * AddHere;

    Leaves = NULL;
    AddHere = &Leaves;
    while (Head != NULL) {
        if (!DerivedAnnotatedFormula(Head->AnnotatedFormula)) {
            AddListNode(AddHere,NULL,Head->AnnotatedFormula);
            AddHere = &((*AddHere)->Next);
        }
        Head = Head->Next;
    }
    return(Leaves);
}
//-------------------------------------------------------------------------------------------------
void AddLogicAndTypeAndDefnFormulae(LISTNODE Head,LISTNODE * ParentList, ANNOTATEDFORMULA Target) {

    LISTNODE * AddAfter;
    StatusType Role;

    AddAfter = ParentList;
    while (Head != NULL) {
//----logic, type, and definitions need to go up front
        if ((Role = GetRole(Head->AnnotatedFormula,NULL)) == type || Role == logic || 
Role == definition) {
            AddListNode(AddAfter,*AddAfter,Head->AnnotatedFormula);
            AddAfter = &((*AddAfter)->Next);
        }
        Head = Head->Next;
    }
}
//-------------------------------------------------------------------------------------------------
int UserSemanticsVerification(OptionsType Options,SIGNATURE Signature,LISTNODE Head) {

    LISTNODE Leaves;
    LISTNODE LeafAxioms;
    LISTNODE PrecedingAnnotatedFormulae;
    int OKSoFar;
    int Satisfiable;

    OKSoFar = 1;

//----Check axioms are satisfiable, or at least not unsatisfiable
    Leaves = GetListOfLeaves(Options,Head);
    LeafAxioms = GetListOfAnnotatedFormulaeWithRole(Leaves,axiom_like,Signature);
    PrecedingAnnotatedFormulae = GetListOfAnnotatedFormulaeWithRole(Leaves,logical_non_formula,
Signature);
    LeafAxioms = AppendListsOfAnnotatedTSTPNodes(PrecedingAnnotatedFormulae,LeafAxioms);
    Satisfiable = GDVCheckSatisfiable(Options,LeafAxioms,"leaf_axioms","sat");
    if (Options.TimeLimit == 0) {
        QPRINTF(Options,2)(
"CREATED: Obligation to verify that the axiom(_like) leaves are satisfiable\n");
    } else {
        if (Satisfiable == 1) {
            QPRINTF(Options,2)("SUCCESS: Leaf axiom(_like) formulae are satisfiable\n");
        } else if (Satisfiable == -1) {
            QPRINTF(Options,2)("WARNING: Leaf axiom(_like) formulae are unsatisfiable\n");
        } else {
            QPRINTF(Options,2)("WARNING: Leaf axiom(_like) formulae not (un)satisfiable\n");
        }
    }
    FreeListOfAnnotatedFormulae(&LeafAxioms,Signature);
    FreeListOfAnnotatedFormulae(&Leaves,Signature);
    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int ESplitVerification(OptionsType Options,LISTNODE Head,SIGNATURE Signature,int * NumberOfSplits) {

    extern int GlobalInterrupted;
    LISTNODE Target;
    int OKSoFar;
    String UsefulInfo;
    int UserCheckParentRelevance;
    String FormulaName;
    String FileName;
    int NumberOfParents;
    StringParts ParentNames = NULL;
    char * ListParentNames;
    LISTNODE ParentAnnotatedFormulae;
    String SplitDefinitionNames;
    ANNOTATEDFORMULA SplitParent;

    OKSoFar = 1;
    *NumberOfSplits = 0;
    Target = Head;
    while (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Target != NULL) {
        GetName(Target->AnnotatedFormula,FormulaName);
        CleanTheFileName(FormulaName,FileName);
//DEBUG PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,1);

//----esplit parent to be inferred from its children, with relevance check
        if (GetUsefulInfoTerm(Target->AnnotatedFormula,"psuedo_split_to",1,UsefulInfo) != NULL) {
            UserCheckParentRelevance = Options.CheckParentRelevance;
            Options.CheckParentRelevance = 1;
//----Get the split children's names
            ExtractTermArguments(UsefulInfo);
            FreeStringParts(&ParentNames);
            NumberOfParents = Tokenize(UsefulInfo,&ParentNames,",");
            ListParentNames = MakePrintableList(ParentNames,NumberOfParents,NULL);
//----Make list of split children
            GetNodesForNames(Head,ParentNames,NumberOfParents,&ParentAnnotatedFormulae,NULL,
Signature);
            if (!CorrectlyInferred(Options,Signature,NULL,Target->AnnotatedFormula,FormulaName,
ParentAnnotatedFormulae,ListParentNames,"thm",FileName,-1,"")) {
                OKSoFar = 0;
            } 
            Free((void **)&ListParentNames);
//----Free the parents list
            FreeListOfAnnotatedFormulae(&ParentAnnotatedFormulae,Signature);
            Options.CheckParentRelevance = UserCheckParentRelevance;
            (*NumberOfSplits)++;
        }

//----esplit child, to be inferred from the parent and the definitions
//----This is done only if esplit definition were not expected, and therefore
//----created by GDV and the right tags inserted to make all this possible.
//----Hopefully in the future this will be unused.
        if (GetUsefulInfoTerm(Target->AnnotatedFormula,"psuedo_split_from",1,UsefulInfo) != NULL) {
//----Get the split parent's name
            ExtractTermArguments(UsefulInfo);
//----Get the split definitions
            if ((SplitParent = GetAnnotatedFormulaFromListByName(Head,UsefulInfo)) == NULL) {
                CodingError("Missing split parent");
            } 
            GetSplitDefinitionNames(Options,Head,SplitParent,SplitDefinitionNames);
            strcat(UsefulInfo,"\n");
            strcat(UsefulInfo,SplitDefinitionNames);
            FreeStringParts(&ParentNames);
            NumberOfParents = Tokenize(UsefulInfo,&ParentNames,"\n");
            ListParentNames = MakePrintableList(ParentNames,NumberOfParents,NULL);
//----Make list of split children
            GetNodesForNames(Head,ParentNames,NumberOfParents,&ParentAnnotatedFormulae,NULL,
Signature);
            if (!CorrectlyInferred(Options,Signature,NULL,Target->AnnotatedFormula,FormulaName,
ParentAnnotatedFormulae,ListParentNames,"thm",FileName,-1,"")) {
                OKSoFar = 0;
            } else {
                AddVerifiedTag(Target->AnnotatedFormula,Signature,"psuedo_split");
            }
            Free((void **)&ListParentNames);
//----Free the parents list
            FreeListOfAnnotatedFormulae(&ParentAnnotatedFormulae,Signature);
            (*NumberOfSplits)++;
        }

        Target = Target->Next;
    }
    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int SRSplitVerification(OptionsType Options,LISTNODE Head,SIGNATURE Signature,
int * NumberOfSplits) {

    extern int GlobalInterrupted;
    LISTNODE Target;
    int OKSoFar;
    String UsefulInfo;
    int UserCheckParentRelevance;
    String FormulaName;
    String FileName;
    int NumberOfParents;
    StringParts ParentNames = NULL;
    char * ListParentNames;
    LISTNODE ParentAnnotatedFormulae;
    LISTNODE Parent;
    int OccurenceNumber;

    OKSoFar = 1;
    *NumberOfSplits = 0;
    Target = Head;
    while (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Target != NULL) {
        GetName(Target->AnnotatedFormula,FormulaName);
        CleanTheFileName(FormulaName,FileName);
        strcat(FileName,".split");
//DEBUG PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,1);

//----split parent negation to be inferred from its negated children, 
//----with relevance check
        OccurenceNumber = 1;
        while (GetUsefulInfoTerm(Target->AnnotatedFormula,"explicit_split_to",OccurenceNumber,
UsefulInfo) != NULL) {
            OccurenceNumber++;
            UserCheckParentRelevance = Options.CheckParentRelevance;
            Options.CheckParentRelevance = 1;
//----Get the split children's names
            ExtractTermArguments(UsefulInfo);
            FreeStringParts(&ParentNames);
            NumberOfParents = Tokenize(UsefulInfo,&ParentNames,",");
            ListParentNames = MakePrintableList(ParentNames,NumberOfParents,NULL);
//----Make list of split children
            GetNodesForNames(Head,ParentNames,NumberOfParents,&ParentAnnotatedFormulae,NULL,
Signature);
            NegateListOfAnnotatedTSTPNodes(ParentAnnotatedFormulae,0);
            Negate(Target->AnnotatedFormula,0);
//----Sneakily add all the solution logic, type, definition formulae for THF and TFF
            AddLogicAndTypeAndDefnFormulae(Head,&ParentAnnotatedFormulae,Target->AnnotatedFormula);
            if (!CorrectlyInferred(Options,Signature,NULL,Target->AnnotatedFormula,FormulaName,
ParentAnnotatedFormulae,ListParentNames,"thm",FileName,-1,"(Negated formulae for split)")) {
                OKSoFar = 0;
            } else {
                QPRINTF(Options,2)(
"WARNING: Incomplete check of split from %s to %s\n",FormulaName,ListParentNames);
                Parent = ParentAnnotatedFormulae;
                while (Parent != NULL) {
                    AddVerifiedTag(Parent->AnnotatedFormula,Signature,"explicit_split");
                    Parent = Parent->Next;
                }
            }
//----Sneakily remove all the type formulae for THF and TFF
            RemoveAnnotatedFormulaWithRole(&ParentAnnotatedFormulae,Signature,type);
            Negate(Target->AnnotatedFormula,1);
            NegateListOfAnnotatedTSTPNodes(ParentAnnotatedFormulae,1);
            Free((void **)&ListParentNames);
//----Free the parents list
            FreeListOfAnnotatedFormulae(&ParentAnnotatedFormulae,Signature);
            Options.CheckParentRelevance = UserCheckParentRelevance;
            (*NumberOfSplits)++;
        }
        Target = Target->Next;
    }

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int JoinVerification(OptionsType Options,LISTNODE Head,SIGNATURE Signature,int * NumberOfJoins) {

    extern int GlobalInterrupted;
    LISTNODE Target;
    int OKSoFar;
    TERM JoinRecord;
    char * AllParentNames;
    int NumberOfParents;
    StringParts ParentNames = NULL;
    LISTNODE ParentAnnotatedFormulae;
    LISTNODE Parent;
    LISTNODE ThisParentList;
    String FormulaName;
    String FileName;
    String ThisFileName;
    int ThisParentIndex;

    OKSoFar = 1;
    *NumberOfJoins = 0;
    Target = Head;
    while (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Target != NULL) {
        GetName(Target->AnnotatedFormula,FormulaName);
        CleanTheFileName(FormulaName,FileName);
//DEBUG PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,1);

        if ((JoinRecord = GetInferenceInfoTERM(Target->AnnotatedFormula,"__inference_rule__")) != 
NULL && GetArity(JoinRecord) == 2 && !strcmp(GetSymbol(JoinRecord->Arguments[0]),"join")) {
//----Get the parents' in various ways
            AllParentNames = GetNodeParentNames(Target->AnnotatedFormula,0,NULL);
            FreeStringParts(&ParentNames);
            NumberOfParents = Tokenize(AllParentNames,&ParentNames,"\n");
            GetNodesForNames(Head,ParentNames,NumberOfParents,&ParentAnnotatedFormulae,NULL,
Signature);
            Parent = ParentAnnotatedFormulae;
            ThisParentIndex = 0;
            while (!GlobalInterrupted && (OKSoFar || 
Options.ForceContinue) && Parent != NULL) {
                ThisParentList = NewListNode(Parent->AnnotatedFormula);
//----Sneakily add all the type formulae for THF and TFF
                AddLogicAndTypeAndDefnFormulae(Head,&ThisParentList,Target->AnnotatedFormula);
                strcpy(ThisFileName,FileName);
                strcat(ThisFileName,".");
                strcat(ThisFileName,ParentNames[ThisParentIndex]);
                if (!CorrectlyInferred(Options,Signature,NULL,Target->AnnotatedFormula,
FormulaName,ThisParentList,ParentNames[ThisParentIndex],"thm",ThisFileName,-1,"")) {
                    OKSoFar = 0;
                } else {
                    (*NumberOfJoins)++;
                }
                FreeListOfAnnotatedFormulae(&ThisParentList,Signature);
                ThisParentIndex++;
                Parent = Parent->Next;
            }
//----Free the parents list
            Free((void **)&AllParentNames);
            FreeListOfAnnotatedFormulae(&ParentAnnotatedFormulae,Signature);
            if (OKSoFar) {
                AddVerifiedTag(Target->AnnotatedFormula,Signature,"thm");
            }
        }
        Target = Target->Next;
    }

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int ProofByContradictionVerification(OptionsType Options,LISTNODE Head,SIGNATURE Signature,
int * NumberOfContradictions) {

    extern int GlobalInterrupted;
    LISTNODE Target;
    int OKSoFar;
    String UsefulInfo;
    String FormulaName;
    String FileName;
    int NumberOfParents;
    StringParts ParentNames = NULL;
    LISTNODE ParentAnnotatedFormulae;

    OKSoFar = 1;
    *NumberOfContradictions = 0;
    Target = Head;
    while (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Target != NULL) {
        GetName(Target->AnnotatedFormula,FormulaName);
        CleanTheFileName(FormulaName,FileName);
//DEBUG PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,1);

//----Proofs by contradiction
        if (GetUsefulInfoTerm(Target->AnnotatedFormula,"proved_by_contradiction",1,UsefulInfo) != 
NULL) {
//----Get the parent's name
            ExtractTermArguments(UsefulInfo);
            NumberOfParents = 1;
            ParentNames[0] = UsefulInfo;
            GetNodesForNames(Head,ParentNames,NumberOfParents,&ParentAnnotatedFormulae,NULL,
Signature);
            NegateListOfAnnotatedTSTPNodes(ParentAnnotatedFormulae,0);
            if (!CorrectlyInferred(Options,Signature,NULL,Target->AnnotatedFormula,FormulaName,
ParentAnnotatedFormulae,UsefulInfo,"thm",FileName,-1,"(Negated parent for PbC)")) {
                OKSoFar = 0;
            } else {
                AddVerifiedTag(Target->AnnotatedFormula,Signature,"proved_by_contradiction");
            }
            NegateListOfAnnotatedTSTPNodes(ParentAnnotatedFormulae,1);
//----Free the parents list
            FreeListOfAnnotatedFormulae(&ParentAnnotatedFormulae,Signature);
            (*NumberOfContradictions)++;
        }
        Target = Target->Next;
    }

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int VerifyDischarge(OptionsType Options,SIGNATURE Signature,LISTNODE Head,
ANNOTATEDFORMULA InferredFormula,StringParts DischargedNames,LISTNODE PrecedingAnnotatedFormulae,
int NumberOfDischargedNames) {

    extern int GlobalInterrupted;
    char * AllParentNames;
    char * ListParentNames;
    StringParts ParentNames = NULL;
    int NumberOfParents;
    int ParentIndex;
    int ShiftIndex;
    int AssumptionIndex;
    int OKSoFar;
    String InferredName;
    String AssumptionName;
    String DischargeFileName;
    String CleanedInferredName;
    ANNOTATEDFORMULA Assumption;
    LISTNODE AssumptionList;
    LISTNODE ParentAnnotatedFormulae;
    LISTNODE * PrecedingAnnotatedFormulaeNext;

//----Preparation for the later non-assumption check, need to extract non-assumption parents
    AllParentNames = GetNodeParentNames(InferredFormula,0,NULL);
    FreeStringParts(&ParentNames);
    NumberOfParents = Tokenize(AllParentNames,&ParentNames,"\n");

//----Find the end of the preceding annotated formulae
    PrecedingAnnotatedFormulaeNext = &PrecedingAnnotatedFormulae;
    while (*PrecedingAnnotatedFormulaeNext != NULL) {
        PrecedingAnnotatedFormulaeNext = &((*PrecedingAnnotatedFormulaeNext)->Next);
    }

//----Inferred must be LC of each negated assumption
    GetName(InferredFormula,InferredName);
    AssumptionIndex = 0;
    OKSoFar = 1;
    while (!GlobalInterrupted && OKSoFar && AssumptionIndex < NumberOfDischargedNames) {
        strcpy(AssumptionName,DischargedNames[AssumptionIndex]);
        if ((Assumption = GetAnnotatedFormulaFromListByName(Head,AssumptionName)) == NULL) {
            QPRINTF(Options,2)("FAILURE: Missing assumption '%s'\n",AssumptionName);
            OKSoFar = 0;
        }
//----Remove assumption from parents list
        ParentIndex = 0;
        while (ParentIndex < NumberOfParents) {
            if (!strcmp(ParentNames[ParentIndex],AssumptionName)) {
                for (ShiftIndex=ParentIndex;ShiftIndex < NumberOfParents-1;ShiftIndex++) {
                    ParentNames[ShiftIndex] = ParentNames[ShiftIndex+1];
                }
                NumberOfParents--;
                ParentIndex = NumberOfParents+1;
            } else {
                ParentIndex++;
            }
        }
        if (ParentIndex == NumberOfParents) {
            QPRINTF(Options,2)("FAILURE: Discharged assumption '%s' not a parent\n",
AssumptionName);
            OKSoFar = 0;
        }

//----Do the semantic discharge
        AssumptionList = NULL;
        Negate(Assumption,0);
        AddListNode(&AssumptionList,NULL,Assumption);
        CleanTheFileName(AssumptionName,DischargeFileName);
        strcat(DischargeFileName,"_discharge");
        strcpy(AssumptionName,DischargeFileName);
        strcat(AssumptionName,"_negated");
        *PrecedingAnnotatedFormulaeNext = AssumptionList;
        if (!CorrectlyInferred(Options,Signature,NULL,InferredFormula,InferredName,
PrecedingAnnotatedFormulae,AssumptionName,"thm",DischargeFileName,-1,"")) {
            OKSoFar = 0;
        }
        *PrecedingAnnotatedFormulaeNext = NULL;
        FreeListOfAnnotatedFormulae(&AssumptionList,Signature);
        Negate(Assumption,1);
        AssumptionIndex++;
    }

    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
//----Inferred must be LC of all real (not discharged) parents
        GetName(InferredFormula,InferredName);
        CleanTheFileName(InferredName,CleanedInferredName);
        strcpy(InferredName,CleanedInferredName);
        ListParentNames = MakePrintableList(ParentNames,NumberOfParents,NULL);
        GetNodesForNames(Head,ParentNames,NumberOfParents,&ParentAnnotatedFormulae,NULL,Signature);
        *PrecedingAnnotatedFormulaeNext = ParentAnnotatedFormulae;
        if (!CorrectlyInferred(Options,Signature,NULL,InferredFormula,InferredName,
PrecedingAnnotatedFormulae,ListParentNames,"thm",InferredName,-1,"")) {
            OKSoFar = 0;
        }
        *PrecedingAnnotatedFormulaeNext = NULL;
        FreeListOfAnnotatedFormulae(&ParentAnnotatedFormulae,Signature);
        Free((void **)&ListParentNames);
    }
//----Free the parents lists
    Free((void **)&AllParentNames);

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int DischargeVerification(OptionsType Options,LISTNODE Head,SIGNATURE Signature,
int * NumberOfDischarges) {

    extern int GlobalInterrupted;
    LISTNODE Target;
    LISTNODE PrecedingAnnotatedFormulae;
    LISTNODE DerivationDefinitions;
    int OKSoFar;
    char * AllDischargedNames;
    TERM DischargeList;
    StringParts DischargedNames = NULL;
    int NumberOfDischargedNames;
    TERM TopLevelDischargeInfoTerm;
    String FormulaName;
    String SZSStatus;

    OKSoFar = 1;
    *NumberOfDischarges = 0;
    Target = Head;
//----Get the necessary preceeding formulae
    PrecedingAnnotatedFormulae = GetListOfAnnotatedFormulaeWithRole(Head,logical_non_formula,
Signature);
    DerivationDefinitions = GetListOfAnnotatedFormulaeWithRole(Head,definition,Signature);
    PrecedingAnnotatedFormulae = AppendListsOfAnnotatedTSTPNodes(PrecedingAnnotatedFormulae,
DerivationDefinitions);

    while (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Target != NULL) {
        GetName(Target->AnnotatedFormula,FormulaName);
//DEBUG PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,1);

//----Get all the discharged names - if some then discharge has been done
        if ((AllDischargedNames = GetDischargedNames(Target->AnnotatedFormula,&DischargeList)) != 
NULL) {
            FreeStringParts(&DischargedNames);
            NumberOfDischargedNames = Tokenize(AllDischargedNames,&DischargedNames,",");

//----Get SZS status
            if (GetInferenceStatus(Target->AnnotatedFormula,SZSStatus) == NULL) {
                QPRINTF(Options,1)(
"WARNING: Cannot get SZS status for %s, assuming thm\n",FormulaName);
                strcpy(SZSStatus,"thm");
            } 
//----SZS status must be thm
            if (strcmp(SZSStatus,"thm")) {
                QPRINTF(Options,2)(
"FAILURE: Discharge inference with non-thm status in '%s'\n",FormulaName);
                OKSoFar = 0;
//----Check that discharges are all at top level. Temporary until I can deal with nested ones
            } else if ((TopLevelDischargeInfoTerm = GetInferenceInfoTERM(
Target->AnnotatedFormula,"discharge")) == NULL ||
GetArity(TopLevelDischargeInfoTerm) != 2 ||
GetArity(TopLevelDischargeInfoTerm->Arguments[1]) != NumberOfDischargedNames) {
                QPRINTF(Options,2)("FAILURE: Non-top level discharge in '%s'\n",FormulaName);
                OKSoFar = 0;
            } else if (!VerifyDischarge(Options,Signature,Head,Target->AnnotatedFormula,
DischargedNames,PrecedingAnnotatedFormulae,NumberOfDischargedNames)) {
                OKSoFar = 0;
            } else {
                AddVerifiedTag(Target->AnnotatedFormula,Signature,"discharge");
            }   
            Free((void **)&AllDischargedNames);
            (*NumberOfDischarges)++;
        }
        Target = Target->Next;
    }
    FreeListOfAnnotatedFormulae(&PrecedingAnnotatedFormulae,Signature);

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
//----Incomplete check. Complex parent to be inferred from definition and inferred
int EApplyDefVerification(OptionsType Options,LISTNODE Head,SIGNATURE Signature,
int * NumberOfApplys) {

    extern int GlobalInterrupted;
    int OKSoFar;
    LISTNODE Target;
    TERM InferenceRule;
    String FormulaName;
    LISTNODE Parents;
    LISTNODE ComplexConjecture;
    String ComplexName;
    String ApplyDefFileName;
    char * ParentsNames;

    OKSoFar = 1;
    *NumberOfApplys = 0;
    Target = Head;
    while (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Target != NULL) {
        if ((InferenceRule = GetInferenceRuleTERM(Target->AnnotatedFormula)) != NULL && 
!strcmp(GetSymbol(InferenceRule),"apply_def")) {
            GetName(Target->AnnotatedFormula,FormulaName);
//DEBUG printf("doing apply_def for %s\n",FormulaName);
//DEBUG PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,1);
            if (!GetNodeParentList(Target->AnnotatedFormula,Head,&Parents,Signature) || 
Parents == NULL) {
                QPRINTF(Options,2)("FAILURE: Ill-formed apply_def in '%s'\n",FormulaName);
                return(0);
            }
//----Assume the complex one is first, and is the conjecture
//DEBUG printf("The raw parents are ...\n");
//DEBUG PrintListOfAnnotatedTSTPNodes(stdout,Signature,Parents,tptp,1);
            ComplexConjecture = NULL;
            AddListNode(&ComplexConjecture,NULL,Parents->AnnotatedFormula);
            FreeAListNode(&Parents,Signature);
//DEBUG printf("Complex conjecture ...\n");
//DEBUG PrintListOfAnnotatedTSTPNodes(stdout,Signature,ComplexConjecture,tptp,1);
//DEBUG printf("Parents without complex ...\n");
//DEBUG PrintListOfAnnotatedTSTPNodes(stdout,Signature,Parents,tptp,1);
//----Add inferred to parents
            AddListNode(&Parents,Parents,Target->AnnotatedFormula);
//DEBUG printf("Parents with simple added ...\n");
//DEBUG PrintListOfAnnotatedTSTPNodes(stdout,Signature,Parents,tptp,1);
//----Check it can be proved
            CleanTheFileName(FormulaName,ApplyDefFileName);
            strcat(ApplyDefFileName,"_apply_def");
            ParentsNames = MakePrintableListFromList(Parents,NULL);
            if (CorrectlyInferred(Options,Signature,NULL,ComplexConjecture->AnnotatedFormula,
GetName(ComplexConjecture->AnnotatedFormula,ComplexName),Parents,ParentsNames,"thm",
ApplyDefFileName,-1,"(defn & inferred |= original)")) {
                QPRINTF(Options,2)("WARNING: Incomplete check of apply_def\n");
                AddVerifiedTag(Target->AnnotatedFormula,Signature,"apply_def");
                (*NumberOfApplys)++;
            } else {
                OKSoFar = 0;
                QPRINTF(Options,2)("FAILURE: Cannot discharge apply_def in '%s'\n",FormulaName);
            }
            Free((void **)&ParentsNames);
            FreeListOfAnnotatedFormulae(&Parents,Signature);
            FreeListOfAnnotatedFormulae(&ComplexConjecture,Signature);
        }
        Target = Target->Next;
    }

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
int RuleSpecificVerification(OptionsType Options,LISTNODE Head,SIGNATURE Signature) {

    extern int GlobalInterrupted;
    int OKSoFar;
    int NumberOfInstances;

    OKSoFar = 1;

// //----E's apply_defs
//     if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
//         if (EApplyDefVerification(Options,Head,Signature,&NumberOfInstances)) {
// //----Report only if there are some
//             if (NumberOfInstances > 0) {
//                 QPRINTF((Options),2)("SUCCESS: E apply_defs verified\n");
//             }
//         } else {
//             OKSoFar = 0;
//         }
//     }

//----Esplits
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
        if (ESplitVerification(Options,Head,Signature,&NumberOfInstances)) {
//----Report only if there are some
            if (NumberOfInstances > 0) {
                QPRINTF((Options),2)("SUCCESS: E splits are verified\n");
            }
        } else {
            OKSoFar = 0;
        }
    }

//----SR splits
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
        if (SRSplitVerification(Options,Head,Signature,&NumberOfInstances)) {
//----Report only if there are some
            if (NumberOfInstances > 0) {
                QPRINTF((Options),2)("SUCCESS: SR splits are verified\n");
            }
        } else {
            OKSoFar = 0;
        }
    }

//----Joins
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
        if (JoinVerification(Options,Head,Signature,&NumberOfInstances)) {
//----Report only if there are some
            if (NumberOfInstances > 0) {
                QPRINTF((Options),2)("SUCCESS: Split joins are verified\n");
            }
        } else {
            OKSoFar = 0;
        }
    }

//----Proofs by contradiction
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
        if (ProofByContradictionVerification(Options,Head,Signature,&NumberOfInstances)) {
//----Report only if there are some
            if (NumberOfInstances > 0) {
                QPRINTF((Options),2)("SUCCESS: Proof by contradiction is verified\n");
            }
        } else {
            OKSoFar = 0;
        }
    }

//----Discharge of assumptions
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
        if (DischargeVerification(Options,Head,Signature,&NumberOfInstances)) {
//----Report only if there are some
            if (NumberOfInstances > 0) {
                QPRINTF((Options),2)("SUCCESS: Discharge of assumptions verified\n");
            }
        } else {
            OKSoFar = 0;
        }
    }

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
void SplitIntoSatisfiableLists(OptionsType Options, LISTNODE Head,SIGNATURE Signature,
LISTNODE * PositiveHead,LISTNODE * NegativeHead,LISTNODE * NeitherHead) {

    int PositiveOrNegative;
    int TypeFormula;
    LISTNODE * AddPositiveHere;
    LISTNODE * AddNegativeHere;
    LISTNODE * AddNeitherHere;

    *PositiveHead = NULL;
    *NegativeHead = NULL;
    *NeitherHead = NULL;
    AddPositiveHere = PositiveHead;
    AddNegativeHere = NegativeHead;
    AddNeitherHere = NeitherHead;
    while (Head != NULL) {
        PositiveOrNegative = 0;
        TypeFormula = CheckRole(GetRole(Head->AnnotatedFormula,NULL),type);
        if (TypeFormula || AnnotatedFormulaTrueInInterpretation(Head->AnnotatedFormula,positive)) {
            AddListNode(AddPositiveHere,NULL,Head->AnnotatedFormula);
            AddPositiveHere = &((*AddPositiveHere)->Next);
            PositiveOrNegative = 1;
        }
        if (TypeFormula || AnnotatedFormulaTrueInInterpretation(Head->AnnotatedFormula,negative)) {
            AddListNode(AddNegativeHere,NULL,Head->AnnotatedFormula);
            AddNegativeHere = &((*AddNegativeHere)->Next);
            PositiveOrNegative = 1;
        }
        if (TypeFormula || !PositiveOrNegative) {
            AddListNode(AddNeitherHere,NULL,Head->AnnotatedFormula);
            AddNeitherHere = &((*AddNeitherHere)->Next);
        }
        Head = Head->Next;
    }

//----Check if any left over
    if (*NeitherHead == NULL) {
        QPRINTF(Options,2)("WOOHOOO: All problem formulae are positive or negative\n");
    } else if (GDVCheckSatisfiable(Options,*NeitherHead,"neither","sat") == 1) {
        QPRINTF(Options,2)("WOOHOOO: All problem formulae are in a satisfiable set\n");
    } else {
        QPRINTF(Options,2)("WARNING: Some problem formulae are not in a satisfiable set\n");
//----Free the neither list (making the head NULL) if no use
        FreeListOfAnnotatedFormulae(NeitherHead,Signature);
    }
}
//-------------------------------------------------------------------------------------------------
int LeafVerification(OptionsType Options,LISTNODE Head,LISTNODE ProblemHead,SIGNATURE Signature) {

    extern int GlobalInterrupted;
    extern int GlobalNotVerifiedSteps;
    LISTNODE Target;
    LISTNODE PrecedingAnnotatedFormulae;
    LISTNODE DerivationDefinitions;
    LISTNODE ProblemAxioms;
    LISTNODE ProblemConjectures;
    LISTNODE * PrecedingAnnotatedFormulaeNext;
    String FormulaName;
    String FileBaseName;
    String FileAndNode;
    char * FileRecordName;
    String ProblemFormulaName;
    TERM SourceTerm;
    char * IntroducedType;
    LISTNODE ProblemParents;
    int OKSoFar;
    int ThisOneOK;
    String SymbolDefined;
    int Satisfiable;
    LISTNODE CopyFormulaNode;
    LISTNODE ChoppedOffParents;
    int SymbolDefnResult;

//----Mark all type formulae as checked (although no check is made yet)
    Target = Head;
    OKSoFar = 1;
    while (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Target != NULL) {
//----If not derived and a type and not verified
        if (!DerivedAnnotatedFormula(Target->AnnotatedFormula) &&
CheckRole(GetRole(Target->AnnotatedFormula,NULL),type) &&
//----Not already verified
!VerifiedAnnotatedFormula(Target->AnnotatedFormula,NULL)) {
            AddVerifiedTag(Target->AnnotatedFormula,Signature,"type");
        }
        Target = Target->Next;
    }
    fflush(stdout);

//----Check leaves that did not come from the problem
    Target = Head;
    OKSoFar = 1;
//----Get the necessary preceding formulae
    PrecedingAnnotatedFormulae = GetListOfAnnotatedFormulaeWithRole(Head,logical_non_formula,
Signature);
    DerivationDefinitions = GetListOfAnnotatedFormulaeWithRole(Head,definition,Signature);
    PrecedingAnnotatedFormulae = AppendListsOfAnnotatedTSTPNodes(PrecedingAnnotatedFormulae,
DerivationDefinitions);
    while (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Target != NULL) {
//DEBUG printf("Looking for a leaf\n");PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,1);
        GetName(Target->AnnotatedFormula,FormulaName);
//----If not derived and not verified
//DEBUG printf("Starting derivation leaf named %s\n",FormulaName);fflush(stdout);
        if (!DerivedAnnotatedFormula(Target->AnnotatedFormula) &&
!VerifiedAnnotatedFormula(Target->AnnotatedFormula,NULL)  &&
(SourceTerm = GetSourceTERM(Target->AnnotatedFormula,NULL)) != NULL && 
!strcmp(GetSymbol(SourceTerm),"introduced")) {
            if (GetArity(SourceTerm) == 3) {
//----Verify introduced leaves by their type.
                strcpy(SymbolDefined,"");
                IntroducedType = GetSymbol(SourceTerm->Arguments[0]);
//DEBUG printf("Checking introduced leaf %s with type %s\n",FormulaName,IntroducedType);
//----Check assumptions first because they can look like definitions (because I don't check enough)
                if (!strcmp(IntroducedType,"assumption")) {
                    if (GetRole(Target->AnnotatedFormula,NULL) != assumption) {
                        QPRINTF(Options,2)(
"  ERROR: '%s' is an introduced assumption with (wrong - should be assumption) role %s\n",
FormulaName,StatusToString(GetRole(Target->AnnotatedFormula,NULL)));
                        OKSoFar = 0;
                    } else {
                        QPRINTF(Options,2)(
"WARNING: '%s' is an introduced assumption\n",FormulaName);
                    }
                } else if (!strcmp(IntroducedType,"definition")) {
//DEBUG printf("Checking definition %s\n",FormulaName);
                    if (IsCorrectlySpecifiedDefinition(Target->AnnotatedFormula,SymbolDefined)) {
//DEBUG printf("The symbol that is newly defined is %s\n",SymbolDefined);
                        if ((SymbolDefnResult = IsSymbolDefinition(Target->AnnotatedFormula,
SymbolDefined))) {
                            if (SymbolDefnResult == 1) {
                                QPRINTF(Options,2)(
"SUCCESS: '%s' is a symbol definition of '%s'\n",FormulaName,SymbolDefined);
//----If it passes IsSymbolDefinition it also passes IsCorrectlySpecifiedDefinition. But it could
//----fail IsSymbolDefinition and get past IsCorrectlySpecifiedDefinition.
                            } else {
                                QPRINTF(Options,2)(
"GIFTGOD: '%s' is a non-standard definition of '%s'\n",FormulaName,SymbolDefined);
                                GlobalNotVerifiedSteps++;
                            }
                        } else {
                            QPRINTF(Options,2)(
"FAILURE: '%s' is an invalid definition\n",FormulaName);
                            OKSoFar = 0;
                        }
                    } else {
                        QPRINTF(Options,2)(
"FAILURE: '%s' is an ill-formed definition\n",FormulaName);
                        OKSoFar = 0;
                    }
                } else if (!strcmp(IntroducedType,"tautology")) {
//----Tatutologies must be introduced as axioms
                    if (GetRole(Target->AnnotatedFormula,NULL) == axiom) {
                        CleanTheFileName(FormulaName,FileBaseName);
                        strcat(FileBaseName,"_is_tautology");
//DEBUG printf("The tautology precedings are ...\n");PrintListOfAnnotatedTSTPNodes(stdout,Signature,PrecedingAnnotatedFormulae,tptp,0);
//DEBUG printf("Before CorrectlyInferred\n");PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,0);fflush(stdout);
                        if (CorrectlyInferred(Options,Signature,NULL,Target->AnnotatedFormula,
FormulaName,PrecedingAnnotatedFormulae,NULL,"thm",FileBaseName,-1,"")) {
                            QPRINTF(Options,2)(
"SUCCESS: '%s' is an introduced tautology\n",FormulaName);
                        } else {
                            OKSoFar = 0;
                        }
//DEBUG printf("After CorrectlyInferred\n");PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,0);fflush(stdout);
                    } else {
                        QPRINTF(Options,2)(
"FAILURE: '%s' is a non-axiom introduced tautology\n",FormulaName);
                        OKSoFar = 0;
                    }
                } else if (!strcmp(IntroducedType,"theory")) {
                    if (GetRole(Target->AnnotatedFormula,NULL) == axiom) {
                        QPRINTF(Options,2)(
"GIFTGOD: '%s' is an introduced theory axiom\n",FormulaName);
                        GlobalNotVerifiedSteps++;
                    } else {
                        QPRINTF(Options,2)(
"FAILURE: '%s' is a non-axiom introduced theory axiom\n",FormulaName);
                        OKSoFar = 0;
                    }
                } else {
                    QPRINTF(Options,2)(
"FAILURE: '%s' has an ill-formed introduced %s\n",FormulaName,IntroducedType);
                    OKSoFar = 0;
                }
                if (OKSoFar) {
                    AddVerifiedTag(Target->AnnotatedFormula,Signature,"introduced_leaf");
                } 
            } else {
                QPRINTF(Options,2)(
"FAILURE: '%s' has an ill-formed introduced record\n",FormulaName);
                OKSoFar = 0;
            }
        }
        Target = Target->Next;
    }
    fflush(stdout);
    FreeListOfAnnotatedFormulae(&PrecedingAnnotatedFormulae,Signature);

//----If introduced failed then abort
    if (!OKSoFar) {
        return(OKSoFar);
    }

//----Check other leaves come from the problem, if the problem was supplied
    if (ProblemHead == NULL) {
        QPRINTF(Options,2)("WARNING: No problem provided, cannot do full leaf verification\n");
        ProblemAxioms = NULL;
        ProblemConjectures = NULL;
    } else {
//----Get the necessary preceeding formulae
        PrecedingAnnotatedFormulae = GetListOfAnnotatedFormulaeWithRole(ProblemHead,
logical_non_formula,Signature);
        DerivationDefinitions = GetListOfAnnotatedFormulaeWithRole(Head,definition,Signature);
        PrecedingAnnotatedFormulae = AppendListsOfAnnotatedTSTPNodes(PrecedingAnnotatedFormulae,
DerivationDefinitions);
        PrecedingAnnotatedFormulaeNext = &PrecedingAnnotatedFormulae;
        while (*PrecedingAnnotatedFormulaeNext != NULL) {
            PrecedingAnnotatedFormulaeNext = &((*PrecedingAnnotatedFormulaeNext)->Next);
        }
//----Get a list of all the axiom_like formulae
        ProblemAxioms = GetListOfAnnotatedFormulaeWithRole(ProblemHead,axiom_like,Signature);
//----Extract the conjectures if there is one
        if ((ProblemConjectures = GetListOfAnnotatedFormulaeWithRole(ProblemHead,conjecture,
Signature)) == NULL) {
            ProblemConjectures = GetListOfAnnotatedFormulaeWithRole(ProblemHead,negated_conjecture,
Signature);
        }
//DEBUG printf("The problem axioms are:\n");PrintListOfAnnotatedTSTPNodes(stdout,Signature,ProblemAxioms,tptp,1);
//DEBUG printf("The problem conjecture is:\n");PrintListOfAnnotatedTSTPNodes(stdout,Signature,ProblemConjectures,tptp,1);

//----Check if the entire input (sans conjecture) is satisfiable. Put the types in front.
        *PrecedingAnnotatedFormulaeNext = ProblemAxioms;
        Satisfiable = GDVCheckSatisfiable(Options,PrecedingAnnotatedFormulae,"problem_axioms",
"sat");
        if (Options.TimeLimit == 0) {
            QPRINTF(Options,2)(
"CREATED: Obligation to show that the problem's axiom(_like) formulae are satisfiable\n");
        } else {
            if (Satisfiable == 1) {
                QPRINTF(Options,2)("SUCCESS: Problem axiom(_like) formulae are satisfiable\n");
            } else if (Satisfiable == -1) {
                QPRINTF(Options,2)("WARNING: Problem axiom(_like) formulae are unsatisfiable\n");
            } else {
                QPRINTF(Options,2)("WARNING: Problem axiom(_like) formulae not (un)satisfiable\n");
            }
        }
        *PrecedingAnnotatedFormulaeNext = NULL;

//----For each derivation leaf node, check if the same as a problem node, or can be inferred from 
//----one of the satisfiable lists
        Target = Head;
        while (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Target != NULL) {
//DEBUG printf("Try to verify the node (might not be a leaf)\n");PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,0);fflush(stdout);
//----If not derived and not verified
            if (!DerivedAnnotatedFormula(Target->AnnotatedFormula) &&
!VerifiedAnnotatedFormula(Target->AnnotatedFormula,NULL)) {
                ThisOneOK = 0;
                GetName(Target->AnnotatedFormula,FormulaName);
//DEBUG printf("Starting leaf named %s\n",FormulaName);

//----Don't verify definitions inserted by GDV
                if ((SourceTerm = GetSourceTERM(Target->AnnotatedFormula,NULL)) != NULL && 
!strcmp(GetSymbol(SourceTerm),"creator") && GetArity(SourceTerm) > 0 && 
!strcmp(GetSymbol(SourceTerm->Arguments[0]),"gdv")) {
                    QPRINTF(Options,1)(
"WARNING: GDV leaf %s was created by GDV, and not verified\n",FormulaName);
                    ThisOneOK = 1;
                } else {

//----Look for an original that has been copied, either conjecture or other
                    if (GetRole(Target->AnnotatedFormula,NULL) == conjecture ||
GetRole(Target->AnnotatedFormula,NULL) == negated_conjecture) {
                        ProblemParents = ProblemConjectures;
                    } else {
                        ProblemParents = ProblemAxioms;
                    }
//----Check if there is a file() record, get the node name, compare with parent name
                    if ((FileRecordName = GetFileSourceNameAndNode(Target->AnnotatedFormula,
FileAndNode)) != NULL) {
//DEBUG printf("File record is %s\n",FileRecordName);
                        FileRecordName = strchr(FileAndNode,'\n') + 1;
//DEBUG printf("Looking for a problem formula with name %s\n",FileRecordName);
                    }
                    CopyFormulaNode = NULL;
//----Can't look for copies in LambdaPi/Dedukti case because we need the proof
                    while (OKSoFar && !ThisOneOK && ProblemParents != NULL) {
//----Check if found parent with same name
                        strcpy(ProblemFormulaName,GetName(ProblemParents->AnnotatedFormula,NULL));
//----Remove the numbernames extension (done to avoid name clashes)
                        *strrchr(ProblemFormulaName,'_') = '\0';
//DEBUG printf("Check if %s has the name %s\n",ProblemFormulaName,FileRecordName);fflush(stdout);
//----If they have the same name
                        if (FileRecordName != NULL && !strcmp(FileRecordName,ProblemFormulaName)) {
//DEBUG printf("%s has the same name\n",ProblemFormulaName);
//----If they are the same formula modulo variable renaming. Can't compare names in the formulae
//----because the problem name gets changed to avoid clashes with the name in the derivation.
                            if (SameAnnotatedFormula(Target->AnnotatedFormula,
ProblemParents->AnnotatedFormula,0,1,1,0)) {
                                QPRINTF(Options,2)(
"SUCCESS: Leaf '%s' is a copy of '%s' (from the problem)\n",FormulaName,ProblemFormulaName);
                                CopyFormulaNode = ProblemParents;
                                ThisOneOK = 1;
                            } else {
//----Same name but not same formula - bad
                                QPRINTF(Options,2)(
"FAILURE: Leaf '%s' is not a copy of '%s' (from the problem)\n",FormulaName,ProblemFormulaName);
                                OKSoFar = 0;
                            }
                        } else {
//----If different name but same formula, that's fine
                            if (SameAnnotatedFormula(Target->AnnotatedFormula,
ProblemParents->AnnotatedFormula,0,1,1,0)) {
                                CopyFormulaNode = ProblemParents;
                                QPRINTF(Options,2)(
"SUCCESS: Leaf '%s' is a copy of '%s' (from the problem), but the names don't match\n",
FormulaName,GetName(CopyFormulaNode->AnnotatedFormula,NULL));
                                ThisOneOK = 1;
                            }
                        }
                        ProblemParents = ProblemParents->Next;
                    }
//----Don't accept copy by name in LambdaPi/Deduckti, because I need a proof
                    if (OKSoFar && ThisOneOK && CopyFormulaNode != NULL) {
                        if (Options.GenerateObligations || Options.GenerateLambdaPiFiles ||
Options.GenerateDeduktiFiles) {
                            QPRINTF(Options,2)(
" NOTICE: Leaf %s is a copy of %s (from the problem), but a proof is required\n",
FormulaName,GetName(CopyFormulaNode->AnnotatedFormula,NULL));
                            ThisOneOK = 0;
                        } else {
//----Already reported success above in a specific way
                        }
                    } else {
                        QPRINTF(Options,2)(
"WARNING: Leaf '%s' is not a copy of any problem formula\n",FormulaName);
                    }

//----If not found to be a copy, try inferencing
                    if (OKSoFar && Options.Unacceptability > 1 && !ThisOneOK) {
//----Reset the ProblemParents that got moved above
                        if (CopyFormulaNode != NULL) {
                            ProblemParents = CopyFormulaNode;
//----Remove the remaining formulae from parent list - must put them back afterwards
                            ChoppedOffParents = ProblemParents->Next;
                            ProblemParents->Next = NULL;
                        } else {
                            ChoppedOffParents = NULL;
//----If I don't know which one, try them all as parents
                            if (GetRole(Target->AnnotatedFormula,NULL) == conjecture ||
GetRole(Target->AnnotatedFormula,NULL) == negated_conjecture) {
                                ProblemParents = ProblemConjectures;
                            } else {
                                ProblemParents = ProblemAxioms;
                            }
                        }
//----Check if ConjectureFromProblem->AnnotatedFormula is a theorem of Types with the parents 
//----tagged on the end - sneaky hey?
                        *PrecedingAnnotatedFormulaeNext = ProblemParents;
                        CleanTheFileName(FormulaName,FileBaseName);
//----Add conj and leaf tag for ZenonModulo
                        FlipExternalSystemFlag(Options,Target->AnnotatedFormula,"ZenonModulo",
GetConjTag(Options),1,Signature);
//----No longer used by ZenonModulo
                        FlipExternalSystemFlag(Options,Target->AnnotatedFormula,"ZenonModulo",
"gdv_leaf",1,Signature);
//----Leaves must be equivalent to single parent
                        if (CorrectlyInferred(Options,Signature,NULL,Target->AnnotatedFormula,
FormulaName,PrecedingAnnotatedFormulae,
CopyFormulaNode != NULL ? GetName(CopyFormulaNode->AnnotatedFormula,NULL) : "the problem",
CopyFormulaNode != NULL ? "eqv" : "thm",FileBaseName,-1,"")) {
                            if (Options.GenerateObligations) {
                                QPRINTF(Options,2)(
"CREATED: Obligation to verify that leaf %s is a thm of the problem formulae\n",FormulaName);
                            }
                            ThisOneOK = 1;
                        } else {
                            QPRINTF(Options,2)(
"FAILURE: Leaf '%s' cannot be shown to be a thm of the problem formulae\n",FormulaName);
                        }
//----Remove the ZenonModulo flags 
                        FlipExternalSystemFlag(Options,Target->AnnotatedFormula,"ZenonModulo",
GetConjTag(Options),0,Signature);
//----No longer used by ZenonModulo
                        FlipExternalSystemFlag(Options,Target->AnnotatedFormula,"ZenonModulo",
"gdv_leaf",0,
Signature);
                        *PrecedingAnnotatedFormulaeNext = NULL;
//----Link the problem parents back up
                        if (CopyFormulaNode != NULL) {
                            ProblemParents->Next = ChoppedOffParents;
                        }
                    } 
                }
                if (OKSoFar && ThisOneOK) {
                    AddVerifiedTag(Target->AnnotatedFormula,Signature,"leaf");
                } 
                OKSoFar *= ThisOneOK;
            }
            Target = Target->Next;
        }
    }

//----Free the satisfiable lists and the problem list
    FreeListOfAnnotatedFormulae(&PrecedingAnnotatedFormulae,Signature);
    FreeListOfAnnotatedFormulae(&ProblemAxioms,Signature);
    FreeListOfAnnotatedFormulae(&ProblemConjectures,Signature);

    if (OKSoFar) {
        if (Options.TimeLimit == 0) {
            QPRINTF(Options,2)("CREATED: Obligations to verify leaves\n");
        } else {
            QPRINTF(Options,2)("SUCCESS: Leaves are verified\n");
        }
    }
    fflush(stdout);

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
SZSResultType CombineTwoSZSStatusesForVerification(SZSResultType SZS1,SZSResultType SZS2) {

    if (SZS1 == THM && SZS2 == THM) {
        return(THM);
    }
    if ((SZS1 == THM && SZS2 == ESA) || (SZS1 == ESA && SZS2 == THM)) {
        return(ESA);
    }
    if ((SZS1 == THM && SZS2 == CTH) || (SZS1 == CTH && SZS2 == THM)) {
        return(CTH);
    }
    if ((SZS1 == THM && SZS2 == ECS) || (SZS1 == ECS && SZS2 == THM)) {
        return(ECS);
    }

    if (SZS1 == CTH && SZS2 == CTH) {
        return(THM);
    }
    if ((SZS1 == CTH && SZS2 == ESA) || (SZS1 == ESA && SZS2 == CTH)) {
        return(ECS);
    }
    if ((SZS1 == CTH && SZS2 == ECS) || (SZS1 == ECS && SZS2 == CTH)) {
        return(ESA);
    }

    if (SZS1 == ESA && SZS2 == ESA) {
        return(ESA);
    }
    if ((SZS1 == ESA && SZS2 == ECS) || (SZS1 == ECS && SZS2 == ESA)) {
        return(ECS);
    }

    if (SZS1 == ECS && SZS2 == ECS) {
        return(ESA);
    }

    return(NOC);
}
//-------------------------------------------------------------------------------------------------
SZSResultType CombineSZSStatusesForVerification(SZSResultArray SZSArray,int NumberOfSZSResults) {

    int Index;
    SZSResultType SZSResult;

    SZSResult = SZSArray[0];
    Index = 1;
    while (SZSResult != NOC && Index < NumberOfSZSResults) {
//DEBUG printf("Combining %s with %s ",SZSResultToString(SZSResult),SZSResultToString(SZSArray[Index]));
        SZSResult = CombineTwoSZSStatusesForVerification(SZSResult,SZSArray[Index]);
//DEBUG printf(" and got %s\n",SZSResultToString(SZSResult));
        Index++;
    }
    return(SZSResult);
}
//-------------------------------------------------------------------------------------------------
//----Get the SZS status when there are multiple from nested inference() records. Return the last
//----argument (planning for NULL if never found, but now I default).
SZSResultType GetSZSStatusForVerification(OptionsType Options,ANNOTATEDFORMULA Target,
LISTNODE ParentAnnotatedFormulae) {

    SZSResultArray SZSArray;
    SZSResultType CombinedResult;
    int NumberOfSZSResults;

    if ((SZSArray = GetInferenceSZSStatuses(Target,NULL,&NumberOfSZSResults)) == NULL) {
//----If lax make assumptions
        if (Options.Unacceptability > 1) {
//----If none, then try special cases (one right now) - negated_conjecture with conjecture and 
//----sole parent
            if (ParentAnnotatedFormulae != NULL && ParentAnnotatedFormulae->Next == NULL &&
GetRole(ParentAnnotatedFormulae->AnnotatedFormula,NULL) == conjecture && 
GetRole(Target,NULL) == negated_conjecture) {
                return(CTH);
            } else {
                return(THM);
            }
        } else {
            return(NOC);
        }
    } else {
        CombinedResult = CombineSZSStatusesForVerification(SZSArray,NumberOfSZSResults);
//----This got malloced in DoGetInferenceInfoTERMsFromInferenceRecord
        Free((void **)&SZSArray);
//DEBUG printf("Found combined status is %s (%d) for\n",SZSResultToString(CombinedResult),CombinedResult);PrintAnnotatedTSTPNode(stdout,Target,tptp,1);
        return(CombinedResult);
    }
}
//-------------------------------------------------------------------------------------------------
//----The Head points to a list of AnnotatedFormula, with a corresponding name in ParentNames. If
//----the parent name has a literal selection, then extract the literals into a new 
//----AnnotatedFormula whose name is from the ParentNames and whose literals are as specified.
//----Then Free the original AnnotatedFormula and make the list node point to the new one.
int FixNodesForDetails(LISTNODE Head,StringParts ParentNames,int NumberOfParents,
SIGNATURE Signature) {

    int ParentNumber;
    SuperString NewAnnotatedFormula;
    SuperString OldAnnotatedFormula;
    char * Colon;
    char * SourceAndUsefulInfo;
    FORMULA ExtractedLiteral;
    SuperString ExtractedLiteralAsString;
    int LiteralNumber;
    LISTNODE NewParsedAnnotatedFormula;

    if (Head == NULL && NumberOfParents == 0) {
        return(1);
    }
    for (ParentNumber=0;ParentNumber<NumberOfParents;ParentNumber++) {
//DEBUG printf("Extracting literals from %s\n",ParentNames[ParentNumber]);
        if ((Colon = strchr(ParentNames[ParentNumber],':')) != NULL) {
            if ((LiteralNumber = atoi(++Colon)) == 0) {
                return(0);
            }
//DEBUG printf("Literal number %d\n",LiteralNumber);
//DEBUG printf("The old annotated formula is:\n"); PrintAnnotatedTSTPNode(stdout,Head->AnnotatedFormula,tptp,1);
            if ((ExtractedLiteral = GetLiteralFromClauseByNumber(Head->AnnotatedFormula->
AnnotatedFormulaUnion.AnnotatedTSTPFormula.FormulaWithVariables->Formula,LiteralNumber)) == NULL) {
//DEBUG printf("Could not get literal number %d\n",LiteralNumber);
                return(0);
            }
            PrintStringTSTPFormula(ExtractedLiteralAsString,tptp_cnf,ExtractedLiteral,0);
//DEBUG printf("The extracted literal as string is %s\n",ExtractedLiteralAsString);
            PrintStringAnnotatedTSTPNode(OldAnnotatedFormula,Head->AnnotatedFormula,tptp,0);
            if ((SourceAndUsefulInfo = strstr(OldAnnotatedFormula,"inference(")) == NULL) {
                return(0);
            }
//DEBUG printf("The old source and useful info is %s\n",SourceAndUsefulInfo);
            sprintf(NewAnnotatedFormula,"cnf('%s',plain,%s,%s",ParentNames[ParentNumber],
ExtractedLiteralAsString,SourceAndUsefulInfo);
//DEBUG printf("The new annotated formula is %s\n",NewAnnotatedFormula);
//----Free the original annotated formula from the list node
            FreeAnnotatedFormula(&(Head->AnnotatedFormula),Signature);
//----Parse the new one and hook in.
            if ((NewParsedAnnotatedFormula = ParseStringOfFormulae(NewAnnotatedFormula,Signature,0,
NULL)) == NULL) {
//DEBUG printf("Could not parse new annotated formula:\n%s",NewAnnotatedFormula); 
                return(0);
            }
            if ((Head->AnnotatedFormula = NewParsedAnnotatedFormula->AnnotatedFormula) == NULL) {
//DEBUG printf("Parse of new annotated formula returned NULL:\n%s",NewAnnotatedFormula); PrintAnnotatedTSTPNode(stdout,Head->AnnotatedFormula,tptp,1);
                Free((void **)&NewParsedAnnotatedFormula);
                return(0);
            }
            Free((void **)&NewParsedAnnotatedFormula);
//DEBUG printf("The new annotated formula is:\n"); PrintAnnotatedTSTPNode(stdout,Head->AnnotatedFormula,tptp,1);
        }
        Head = Head->Next;
    }
    return(1);
}
//-------------------------------------------------------------------------------------------------
//----This is the main part for verifying regular inferences in the derivation
int DerivedVerification(OptionsType Options,LISTNODE Head,LISTNODE EpsilonTerms,
SIGNATURE Signature) {

    extern int GlobalInterrupted;
    LISTNODE Target;
    LISTNODE PrecedingAnnotatedFormulae;
    LISTNODE * PrecedingAnnotatedFormulaeNext;
    LISTNODE DerivationDefinitions;
    String VerifiedTag;
    int OKSoFar;
    String FormulaName;
    String FileName;
    String InferenceRule;
    char * AllParentNames;
    char * ListParentNames;
    LISTNODE ParentAnnotatedFormulae;
    StringParts ParentNames = NULL;
    int NumberOfParents;
    String SZSStatus;
    SZSResultType SZSResult;

    Target = Head;
    OKSoFar = 1;
//----Get the necessary preceeding formulae
    PrecedingAnnotatedFormulae = GetListOfAnnotatedFormulaeWithRole(Head,logical_non_formula,
Signature);
    DerivationDefinitions = GetListOfAnnotatedFormulaeWithRole(Head,definition,Signature);
    PrecedingAnnotatedFormulae = AppendListsOfAnnotatedTSTPNodes(PrecedingAnnotatedFormulae,
DerivationDefinitions);
//----Pass in the epsilon terms if needed
    if (strstr(Options.THMProver,"ZenonModulo") == Options.THMProver) {
        PrecedingAnnotatedFormulae = AppendListsOfAnnotatedTSTPNodes(PrecedingAnnotatedFormulae,
EpsilonTerms);
    }
    PrecedingAnnotatedFormulaeNext = &PrecedingAnnotatedFormulae;
    while (*PrecedingAnnotatedFormulaeNext != NULL) {
        PrecedingAnnotatedFormulaeNext = &((*PrecedingAnnotatedFormulaeNext)->Next);
    }
//----Work through list looking for derived nodes
    while (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Target != NULL) {
//DEBUG printf("checking ...\n"); PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,1);
//----Check if already verified
        if (DerivedAnnotatedFormula(Target->AnnotatedFormula) &&
!VerifiedAnnotatedFormula(Target->AnnotatedFormula,VerifiedTag) &&
//----Explicit splits are dealt with elsewhere, but it may have failed.
GetUsefulInfoTerm(Target->AnnotatedFormula,"explicit_split_from",1,VerifiedTag) == NULL) {
//DEBUG printf("needs to be verified ...\n");
            GetName(Target->AnnotatedFormula,FormulaName);
            CleanTheFileName(FormulaName,FileName);
            GetInferenceRule(Target->AnnotatedFormula,InferenceRule);
//----Get the parents' in various ways
            AllParentNames = GetNodeParentNames(Target->AnnotatedFormula,1,NULL);
            FreeStringParts(&ParentNames);
            NumberOfParents = Tokenize(AllParentNames,&ParentNames,"\n");
            NumberOfParents = UniquifyStringParts(ParentNames);
//DEBUG printf("All the %d parents of %s are %s\n",NumberOfParents,FormulaName,AllParentNames);
            ListParentNames = MakePrintableList(ParentNames,NumberOfParents,NULL);
//DEBUG printf("The parents of %s print as %s\n",FormulaName,ListParentNames);
            GetNodesForNames(Head,ParentNames,NumberOfParents,&ParentAnnotatedFormulae,NULL,
Signature);
//DEBUG printf("The parents are:\n");PrintListOfAnnotatedTSTPNodes(stdout,Signature,ParentAnnotatedFormulae,tptp,1);
            if (!FixNodesForDetails(ParentAnnotatedFormulae,ParentNames,NumberOfParents,
Signature)) {
                QPRINTF(Options,2)("FAILURE: Cannot extract detailed parents for '%s'\n",
FormulaName);
                OKSoFar = 0;
            } else {
//----Sneakily add all the logic, type, and definition formulae 
                *PrecedingAnnotatedFormulaeNext = ParentAnnotatedFormulae;
//DEBUG printf("The preceding and parents are ...\n"); PrintListOfAnnotatedTSTPNodes(stdout,Signature,PrecedingAnnotatedFormulae,tptp,1);

//----No inference rule means a copied formula. Look at only the first parent (which ignores the 
//----type formulae)
                if (!strcmp(InferenceRule,"")) {
//----Check if directly copied
                    if (!Options.GenerateObligations && !Options.GenerateLambdaPiFiles &&
!Options.GenerateDeduktiFiles && SameFormulaInAnnotatedFormulae(Target->AnnotatedFormula,
ParentAnnotatedFormulae->AnnotatedFormula,1,1)) {
                        QPRINTF(Options,2)(
"SUCCESS: '%s' is a copy of '%s'\n",FormulaName,ParentNames[0]);
                        AddVerifiedTag(Target->AnnotatedFormula,Signature,"thm");
                    } else {
//----Not directly copied from another formula, so try inferred.
                        if (!Options.GenerateObligations && !Options.GenerateObligations && 
!Options.GenerateLambdaPiFiles) {
                            QPRINTF(Options,2)(
"WARNING: '%s' is not a copy of '%s', try as thm\n",FormulaName,ParentNames[0]);
                        }
//----Add -conj tag if in the LambdaPi world and using ZenonModulo
                        FlipExternalSystemFlag(Options,Target->AnnotatedFormula,"ZenonModulo",
GetConjTag(Options),1,Signature);
                        if (CorrectlyInferred(Options,Signature,NULL,Target->AnnotatedFormula,
FormulaName,PrecedingAnnotatedFormulae,ListParentNames,"thm",FileName,-1,"")) {
                            AddVerifiedTag(Target->AnnotatedFormula,Signature,"thm");
                        } else {
                            QPRINTF(Options,2)(
"FAILURE: '%s' is not a copy or thm of '%s'\n",FormulaName,ParentNames[0]);
                            OKSoFar = 0;
                        }
                        FlipExternalSystemFlag(Options,Target->AnnotatedFormula,"ZenonModulo",
GetConjTag(Options),0,Signature);
                    }
//----Inferred formula, with an inference() record
                } else {
//----Get SZS status. 
                    if ((SZSResult = GetSZSStatusForVerification(Options,Target->AnnotatedFormula,
ParentAnnotatedFormulae)) == NOC) {
                        QPRINTF(Options,1)("FAILURE: Cannot get an SZS status for %s\n",
FormulaName);
                        OKSoFar = 0;
                    } else {
//----Shit, I wish I had started with the enum :-(
                        strcpy(SZSStatus,SZSResultToString(SZSResult));
                        StringToLower(SZSStatus);
//----Do a stronger check than CTH for negating the conjecture
                        if (!strcmp(SZSStatus,"cth") && NumberOfParents == 1 &&
GetRole(Target->AnnotatedFormula,NULL) == negated_conjecture && 
GetRole(ParentAnnotatedFormulae->AnnotatedFormula,NULL) == conjecture) {
                            strcpy(SZSStatus,"ceq");
                            QPRINTF(Options,2)(
" NOTICE: Making CTH test of '%s' from '%s' into a CEQ test\n",
GetName(Target->AnnotatedFormula,NULL),GetName(ParentAnnotatedFormulae->AnnotatedFormula,NULL));
                        }
//DEBUG printf("Try to prove in file %s with SZSStatus %s\n",FileName,SZSStatus);PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,0);fflush(stdout);
//----Check if inferred from parents
                        FlipExternalSystemFlag(Options,Target->AnnotatedFormula,"ZenonModulo",
GetConjTag(Options),1,Signature);
                        if (CorrectlyInferred(Options,Signature,NULL,Target->AnnotatedFormula,
FormulaName,PrecedingAnnotatedFormulae,ListParentNames,SZSStatus,FileName,-1,"")) {
                            AddVerifiedTag(Target->AnnotatedFormula,Signature,SZSStatus);
                        } else {
                            QPRINTF(Options,2)(
"FAILURE: '%s' is not a %s of its parents\n",FormulaName,SZSStatus);
                            OKSoFar = 0;
                        }
                        FlipExternalSystemFlag(Options,Target->AnnotatedFormula,"ZenonModulo",
GetConjTag(Options),0,Signature);
                    }
                }
            }
//----Free the parents list
            Free((void **)&ListParentNames);
            Free((void **)&AllParentNames);
            FreeListOfAnnotatedFormulae(&ParentAnnotatedFormulae,Signature);
            * PrecedingAnnotatedFormulaeNext = NULL;
        }
        Target = Target->Next;
//DEBUG printf("checked ...\n"); PrintAnnotatedTSTPNode(stdout,Target->AnnotatedFormula,tptp,1);
        fflush(stdout);
    }
//----Free down to the epsilon terms
    PrecedingAnnotatedFormulaeNext = &PrecedingAnnotatedFormulae;
    while (*PrecedingAnnotatedFormulaeNext != NULL &&
*PrecedingAnnotatedFormulaeNext != EpsilonTerms) {
        PrecedingAnnotatedFormulaeNext = &((*PrecedingAnnotatedFormulaeNext)->Next);
    }
    *PrecedingAnnotatedFormulaeNext = NULL;
    FreeListOfAnnotatedFormulae(&PrecedingAnnotatedFormulae,Signature);

    if (OKSoFar) {
        if (Options.TimeLimit == 0) {
            QPRINTF(Options,2)("CREATED: Obligations to verify derived formulae\n");
        } else {
            QPRINTF(Options,2)("SUCCESS: Derived formulae are verified\n");
        }
    }

    return(OKSoFar);
}
//-------------------------------------------------------------------------------------------------
void GetProblemFileName(OptionsType * Options,ANNOTATEDFORMULA AnnotatedFormula,
char * DerivationFileName, char * ProblemFileName) {

    String PossibleFileName;
    String NewPossibleFileName;

//----If name given, use it.
    if (strcmp(ProblemFileName,"")) {
        strcpy(PossibleFileName,ProblemFileName);
//----If no name given look in first formula
    } else if (GetFileSourceNameAndNode(AnnotatedFormula,PossibleFileName) != NULL) {
//----Chop off the \n and node name that was in the file() record
        *strchr(PossibleFileName,'\n') = '\0';
//----Check if it starts with a quote, if not then a mess
        if (PossibleFileName[0] == '\'') {
            PossibleFileName[strlen(PossibleFileName)-1] = '\0';
            strcpy(NewPossibleFileName,PossibleFileName+1);
            strcpy(PossibleFileName,NewPossibleFileName);
            QPRINTF((*Options),3)(" NOTICE: Took problem file name %s from annotated formula %s\n",
PossibleFileName,GetName(AnnotatedFormula,NULL));
        } else {
            strcpy(PossibleFileName,"");
        }
    } else {
        strcpy(PossibleFileName,"");
    }

//----Add derivation file directory on front if not found
    if (strcmp(PossibleFileName,"") && access(PossibleFileName,R_OK) == -1) {
        PathDirname(DerivationFileName,NewPossibleFileName);
        strcat(NewPossibleFileName,PossibleFileName);
        strcpy(PossibleFileName,NewPossibleFileName);
    }
//DEBUG printf("Added dirname to get %s\n",PossibleFileName);

//----Check that it's a readable file
    if (strcmp(PossibleFileName,"") && access(PossibleFileName,R_OK) == 0) {
        strcpy(ProblemFileName,PossibleFileName);
        if (Options->AutoMode) {
            Options->VerifyLeaves = 1;
            QPRINTF((*Options),1)("AUTOSET: Found readable problem file, will check leaves\n");
        }
    } else {
        strcpy(ProblemFileName,"");
    }
} 
//-------------------------------------------------------------------------------------------------
int SetATPSystems(OptionsType * Options,LISTNODE Head,SIGNATURE Signature) {

    SyntaxType Syntax,FinalSyntax;
    StatusType Role;
    int GotNegatedConjecture,GotSyntax;
    LISTNODE CopyOfHead;
    StatisticsType Statistics;
    int IsTXF;
    int IsNTF;

    CopyOfHead = Head;
    Syntax = nontype;
    FinalSyntax = nontype;
    GotNegatedConjecture = GotSyntax = 0;
    IsNTF = 0;
    while (Head != NULL && !GotSyntax) {
        Role = GetRole(Head->AnnotatedFormula,NULL);
//----If a logic specification immediately it's NTF
        if (Role == logic) {
            IsNTF = 1;
        }
        if (CheckRole(Role,logical_formula)) {
            Syntax = GetSyntax(Head->AnnotatedFormula);
            if (FinalSyntax == nontype) {
                FinalSyntax = Syntax;
            }
            Role = GetRole(Head->AnnotatedFormula,NULL);
//----Conjecture defines for sure
            if (Role == conjecture) {
                FinalSyntax = Syntax;
                GotSyntax = 1;
            } else if (Role == negated_conjecture) {
//----Relies on order of enum
                if (!GotNegatedConjecture || Syntax < FinalSyntax) {
                    FinalSyntax = Syntax;
                }
                GotNegatedConjecture = 1;
            } else if (Syntax < FinalSyntax) {
                FinalSyntax = Syntax;
            }
        }
        Head = Head->Next;
    }

    if (FinalSyntax == tptp_cnf || FinalSyntax == tptp_tff) {
        Statistics = GetListStatistics(CopyOfHead,Signature);
        IsTXF = 
Statistics.FormulaStatistics.NumberOfNestedFormulae > 0 ||
Statistics.SymbolStatistics.NumberOfBooleanVariables > 0 ||
Statistics.FormulaStatistics.NumberOfTuples > 0 ||
Statistics.FormulaStatistics.NumberOfITEs > 0 ||
Statistics.FormulaStatistics.NumberOfLets > 0;
    } else {
        IsTXF = 0;
    }
//----Classical
    if (!strcmp(Options->THMProver,"")) {
        switch (Syntax) {
            case tptp_cnf:
            case tptp_fof:
                strcpy(Options->THMProver,DEFAULT_FOF_THEOREM_PROVER);
                break;
            case tptp_tcf:
            case tptp_tff:
                strcpy(Options->THMProver,IsNTF ? DEFAULT_NTF_THEOREM_PROVER :
IsTXF ? DEFAULT_TXF_THEOREM_PROVER : DEFAULT_TFF_THEOREM_PROVER);
                break;
            case tptp_thf:
                strcpy(Options->THMProver,IsNTF ? DEFAULT_NTF_THEOREM_PROVER :
DEFAULT_THF_THEOREM_PROVER);
                break;
            default:
                return(0);
                break;
        }
    }
    if (!strcmp(Options->UNSChecker,"")) {
        switch (Syntax) {
            case tptp_cnf:
            case tptp_fof:
                strcpy(Options->UNSChecker,DEFAULT_FOF_UNSATISFIABILITY_CHECKER);
                break;
            case tptp_tcf:
            case tptp_tff:
                strcpy(Options->UNSChecker,IsNTF ? DEFAULT_NTF_UNSATISFIABILITY_CHECKER :
IsTXF ? DEFAULT_TXF_UNSATISFIABILITY_CHECKER : DEFAULT_TFF_UNSATISFIABILITY_CHECKER);
                break;
            case tptp_thf:
                strcpy(Options->UNSChecker,IsNTF ? DEFAULT_NTF_UNSATISFIABILITY_CHECKER :
DEFAULT_THF_UNSATISFIABILITY_CHECKER);
                break;
            default:
                return(0);
                break;
        }
    }
    if (!strcmp(Options->CSAProver,"")) {
        switch (Syntax) {
            case tptp_cnf:
            case tptp_fof:
                strcpy(Options->CSAProver,DEFAULT_FOF_COUNTERSATISFIABLE_PROVER);
                break;
            case tptp_tcf:
            case tptp_tff:
                strcpy(Options->CSAProver,IsNTF ? DEFAULT_NTF_COUNTERSATISFIABLE_PROVER :
IsTXF ? DEFAULT_TXF_COUNTERSATISFIABLE_PROVER : DEFAULT_TFF_COUNTERSATISFIABLE_PROVER);
                break;
            case tptp_thf:
                strcpy(Options->CSAProver,IsNTF ? DEFAULT_NTF_COUNTERSATISFIABLE_PROVER :
DEFAULT_THF_COUNTERSATISFIABLE_PROVER);
                break;
            default:
                return(0);
                break;
        }
    }
    if (!strcmp(Options->SATChecker,"")) {
        switch (Syntax) {
            case tptp_cnf:
            case tptp_fof:
                strcpy(Options->SATChecker,DEFAULT_FOF_SATISFIABILITY_CHECKER);
                break;
            case tptp_tcf:
            case tptp_tff:
                strcpy(Options->SATChecker,IsNTF ? DEFAULT_NTF_SATISFIABILITY_CHECKER :
IsTXF ? DEFAULT_TXF_SATISFIABILITY_CHECKER : DEFAULT_TFF_SATISFIABILITY_CHECKER);
                break;
            case tptp_thf:
                strcpy(Options->SATChecker,IsNTF ? DEFAULT_NTF_SATISFIABILITY_CHECKER :
DEFAULT_THF_SATISFIABILITY_CHECKER);
                break;
            default:
                return(0);
                break;
        }
    }
    return(1);
}
//-------------------------------------------------------------------------------------------------
void ReportVerification(OptionsType Options,LISTNODE Head,LISTNODE CopyOfHead,
SIGNATURE Signature) {

    String Name;
    String VerifiedInfo;
    ANNOTATEDFORMULA VerifiedFormula;

    printf("SZS output start Verification for %s\n",Options.DerivationFileName);
    while (CopyOfHead != NULL) {
        if ((VerifiedFormula = GetAnnotatedFormulaFromListByName(Head,
GetName(CopyOfHead->AnnotatedFormula,Name))) != NULL &&
VerifiedAnnotatedFormula(VerifiedFormula,VerifiedInfo)) {
//----RIGHT NOW CopyOfHead is Head, because I could not make a copy. See NOCOPY above
//            AddUsefulInformationToAnnotatedFormula(CopyOfHead->AnnotatedFormula,Signature,
// VerifiedInfo);
        }
        PrintAnnotatedTSTPNode(stdout,CopyOfHead->AnnotatedFormula,tptp,1);
        CopyOfHead = CopyOfHead->Next;
    }
    printf("SZS output end Verification for %s\n",Options.DerivationFileName);
}
//-------------------------------------------------------------------------------------------------
void CleanUpExit(void) {

    extern OptionsType * GlobalOptionsForExit;
    extern int GlobalAbnormalExit;
    OptionsType Options;

//DEBUG fprintf(stderr, "cleanup in pid %d\n", getpid());fflush(stdout);

//----Remove the working directory unless keeping it. Done in all cases
    if (GlobalOptionsForExit != NULL && GlobalOptionsForExit->KeepFiles) {
        QPRINTF((*GlobalOptionsForExit),0)("Clean up files\n");
        EmptyAndDeleteDirectory(GlobalOptionsForExit->KeepFilesDirectory);
    }

//----If abnormal then something shit went down, not verified
    if (GlobalAbnormalExit) {
        if (GlobalOptionsForExit != NULL) {
            Options = *GlobalOptionsForExit;
        } else {
            Options.Quietness = 1;
        }
        QPRINTF(Options,3)("STOPPED: Something bad happened\n");
        QPRINTF(Options,3)("%% SZS status GaveUp\n");
        fflush(stdout);
    }
}
//-------------------------------------------------------------------------------------------------
void UnlimitStack(void) {

    struct rlimit StackLimit;

//----Raise our own stack limit as far as the hard limit allows, so deep recursion doesn't 
//----overflow the stack the way the shell's default does.
    if (getrlimit(RLIMIT_STACK,&StackLimit) == 0 &&
StackLimit.rlim_cur != RLIM_INFINITY &&
(StackLimit.rlim_max == RLIM_INFINITY || StackLimit.rlim_cur < StackLimit.rlim_max)) {
        StackLimit.rlim_cur = StackLimit.rlim_max;
        if (setrlimit(RLIMIT_STACK,&StackLimit) != 0) {
            perror("Raising stack size limit");
            exit(EXIT_FAILURE);
        }
    }
}
//-------------------------------------------------------------------------------------------------
int main(int argc,char * argv[]) {

    extern int GlobalInterrupted;
    extern int GlobalNotVerifiedSteps;
    extern int GlobalAbnormalExit;
    extern OptionsType * GlobalOptionsForExit;
    OptionsType Options;
    LISTNODE Head;
    LISTNODE TaggingHead;
    LISTNODE CopyOfHead;
    LISTNODE ProblemHead;
    ROOTLIST RootListHead;
    LISTNODE EpsilonTerms;
    SIGNATURE Signature;
    int OKSoFar;
    ANNOTATEDFORMULA ProvedAnnotatedFormula;
    ANNOTATEDFORMULA RootAnnotatedFormula;

    GlobalInterrupted = 0;
    GlobalNotVerifiedSteps = 0;
    GlobalAbnormalExit = 1;
    GlobalOptionsForExit = NULL;
    atexit(CleanUpExit);

    if (signal(SIGQUIT,GlobalInterruptHandler) == SIG_ERR ||
signal(SIGQUIT,GlobalInterruptHandler) == SIG_ERR) {
        perror("Setting interrupt handler");
        exit(EXIT_FAILURE);
    }
//----Some proofs are deeeeep, e.g., SYN036+1 by E---3.2.0. Need a big stack for building the tree.
    UnlimitStack();

    Options = ProcessCommandLine(InitializeOptions(),argc,argv);
    GlobalOptionsForExit = &Options;

//----Check SystemOnTPTP is available, unless it's not going to be used (TimeLimit == 0)
    if (Options.TimeLimit > 0 && !SystemOnTPTPAvailable(Options.UseLocalSoT)) {
        QPRINTF(Options,4)("  ERROR: SystemOnTPTP is not available\n");
        exit(EXIT_FAILURE);
    }

//----Read the derivation file
    if (access(Options.DerivationFileName,R_OK) != 0) {
        QPRINTF(Options,4)("  ERROR: Could not read %s because %s\n",Options.DerivationFileName,
strerror(errno));
        exit(EXIT_FAILURE);
    } else {
        QPRINTF(Options,2)(" NOTICE: Checking the syntax of the derivation file %s\n",
Options.DerivationFileName);
        if (! PassesBNFParser(Options,Options.DerivationFileName)) {
            QPRINTF(Options,4)("  ERROR: Syntax error in %s\n",Options.DerivationFileName);
            exit(EXIT_FAILURE);
        } else {
            QPRINTF(Options,2)("SUCCESS: Syntax of the derivation file %s is good\n",
Options.DerivationFileName);
        }
        QPRINTF(Options,2)(" NOTICE: Reading the derivation file %s\n",Options.DerivationFileName);
        Signature = NewSignatureWithTypes();
        SetNeedForNonLogicTokens(0);
        if ((Head = ParseFileOfFormulae(Options.DerivationFileName,NULL,Signature,1,NULL)) == 
NULL) {
            QPRINTF(Options,4)("  ERROR: Could not parse %s\n",Options.DerivationFileName);
            exit(EXIT_FAILURE);
        } else {
            QPRINTF(Options,2)("SUCCESS: Parsed the derivation file %s\n",
Options.DerivationFileName);
        }
    }

//----Convert TCF to TFF for now, because it's not highly supported
    QPRINTF(Options,0)("WARNING: Converting TCF to TFF these days\n");
    CopyOfHead = Head;
    while (CopyOfHead != NULL) {
        if (GetSyntax(CopyOfHead->AnnotatedFormula) == tptp_tcf) {
            SetSyntax(CopyOfHead->AnnotatedFormula,tptp_tff);
        }
        CopyOfHead = CopyOfHead->Next;
    }

    if (Options.Quietness == 0) {
        printf("Derivation file contents:\n");
        fflush(stdout);
        PrintListOfAnnotatedTSTPNodes(stdout,Signature,Head,tptp,1);
        fflush(stdout);
    }

    if (!SetATPSystems(&Options,Head,Signature)) {
        QPRINTF(Options,4)("  ERROR: Could not determine type for setting ATP systems");
        exit(EXIT_FAILURE);
    }
    QPRINTF(Options,0)("The ATP systems are: THM %s UNS %s CSA %s SAT %s\n",
Options.THMProver,Options.UNSChecker,Options.CSAProver,Options.SATChecker);

//----Get problem file name sorted out
    GetProblemFileName(&Options,Head->AnnotatedFormula,Options.DerivationFileName,
Options.ProblemFileName);

//----Print the setup is user wants it
    if (Options.PrintSetup) {
        PrintOptions(Options);
        if (Options.PrintSetup == 2) {
//----Very crude exit without cleaning up memory or files.
            exit(EXIT_SUCCESS);
        }
    }

//----Create working directory
    if (!GlobalInterrupted && Options.KeepFiles) {
//----This adds the Options.DerivationFileName onto the Options.KeepFilesDirectory
        if (!CreateKeepFilesDirectory(Options.KeepFilesDirectory,Options.DerivationFileName)) {
            QPRINTF(Options,4)("  ERROR: Could not create working directory %s\n",
Options.KeepFilesDirectory);
            exit(EXIT_FAILURE);
        }
    }

//----Make copy for final output
    CopyOfHead = Head;
//----NOCOPY
//----This breaks things because DuplicateTerm needs a fix to avoid breaking the Signature
//    CopyOfHead = DuplicateListOfAnnotatedFormulae(Head,Signature);

//----Start verification
    OKSoFar = 1;

    QPRINTF(Options,2)(" NOTICE: Starting verification processes\n");
//----User semantic parts, e.g., axiom-like leaf formulae are satisfiable
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Options.VerifyUserSemantics) {
        QPRINTF(Options,0)("Start user semantics verification\n");
        OKSoFar *= UserSemanticsVerification(Options,Signature,Head);
    }
//DEBUG printf("After UserSemanticsVerification\n");fflush(stdout);
//DEBUG PrintListOfAnnotatedTSTPNodes(stdout,Signature,Head,tptp,1);fflush(stdout);

//----Structural completion - failure cannot be forced past
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
        QPRINTF(Options,0)("Start structural completion\n");
        if (!StructuralCompletion(&Options,&Head,Signature,&EpsilonTerms)) {
            OKSoFar = 0;
            if (Options.ForceContinue) {
                Options.ForceContinue = 0;
                QPRINTF(Options,2)(
"FAILURE: Structural completion failure, cannot be forced to continue\n");
            }
        }
    }
//DEBUG printf("After StructuralCompletion\n");fflush(stdout);
//DEBUG PrintListOfAnnotatedTSTPNodes(stdout,Signature,Head,tptp,1);fflush(stdout);
    fflush(stdout);

//----Convert to FOF for semantic parts
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
        QPRINTF(Options,0)("Quantify clauses\n");
        FOFifyList(Head,universal);
    }
    fflush(stdout);
//DEBUG PrintListOfAnnotatedTSTPNodes(stdout,Signature,Head,tptp,1);

//----Get the problem file into memory
    ProblemHead = NULL;
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Options.VerifyLeaves) {
        if (!strcmp(Options.ProblemFileName,"")) {
            QPRINTF(Options,2)("WARNING: No problem file, leaf verification will be incomplete\n");
            ProblemHead = NULL;
        } else {
            QPRINTF(Options,2)(" NOTICE: Reading the problem file %s\n",Options.ProblemFileName);
            if ((ProblemHead = ParseFileOfFormulae(Options.ProblemFileName,NULL,Signature,1,NULL)) 
== NULL) {
                QPRINTF(Options,0)(
"  ERROR: Could not parse problem file %s\n",Options.ProblemFileName);
                exit(EXIT_FAILURE);
            }
        }
//----Clean up symbols not used by problem or derivation
        RemovedUnusedSymbols(Signature);
//DEBUG PrintSignature(Signature);
        if (Options.Quietness == 0) {
            printf("Problem file contents:\n");
            PrintListOfAnnotatedTSTPNodes(stdout,Signature,ProblemHead,tptp,1);
        }
//----Convert CNF problem into FOF for semantic checking
        FOFifyList(ProblemHead,universal);
//----numbernames4 the problem formulae to avoid clashes with derivation formulae
        NumberNamesFormulae(ProblemHead,"p",1);
//        if (Options.Quietness == 0) {
//            printf("Problem file contents as FOF:\n");
//            PrintListOfAnnotatedTSTPNodes(stdout,Signature,ProblemHead,tptp,1);
//        }
    }

//----Structural verification - failure cannot be forced past
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
        QPRINTF(Options,0)("Start structural verification\n");
        if (!StructuralVerification(&Options,Head,ProblemHead,&RootListHead,&RootAnnotatedFormula,
Signature)) {
            OKSoFar = 0;
            if (Options.ForceContinue) {
                Options.ForceContinue = 0;
                QPRINTF(Options,2)("FAILURE: Structural failure, cannot be forced to continue\n");
            }
        }
//DEBUG printf("The ROOT is\n");
//DEBUG PrintAnnotatedTSTPNode(stdout,RootAnnotatedFormula,tptp,1);
    }
    fflush(stdout);
//DEBUG PrintListOfAnnotatedTSTPNodes(stdout,Signature,Head,tptp,1);

//----Get the Proved formula from the assumed root, required for LambdaPi and ZenonModulo (via
//----the GetConjTag() function)
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
        GetProvedAnnotatedFormula(&Options,Head,ProblemHead,RootAnnotatedFormula,
&ProvedAnnotatedFormula,Signature);
    }
//----Leaf verification
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Options.VerifyLeaves) {
        QPRINTF(Options,0)("Start leaf verification\n");
        OKSoFar *= LeafVerification(Options,Head,ProblemHead,Signature);
    }

//----Have option to not go below the leaves
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue) && Options.VerifyDAGInferences) {

//----Inference rule specific parts
        if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
            QPRINTF(Options,0)("Start rule specific verification\n");
            OKSoFar *= RuleSpecificVerification(Options,Head,Signature);
        }
//DEBUG PrintListOfAnnotatedTSTPNodes(stdout,Head,0,1);

//----Derived verification
        if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
            QPRINTF(Options,0)("Start verification of DAG inferences\n");
            OKSoFar *= DerivedVerification(Options,Head,EpsilonTerms,Signature);
        }
    }

//----Print out all the symbols for LambdaPi and Dedukti
    if (!GlobalInterrupted && (OKSoFar || Options.ForceContinue)) {
        if (Options.GenerateLambdaPiFiles) {
            OKSoFar *= WriteLPProofFile(Options,Head,ProblemHead,RootAnnotatedFormula,
ProvedAnnotatedFormula,Signature);
            OKSoFar *= WriteLPSignatureFile(Options,Head,ProblemHead,EpsilonTerms,
RootAnnotatedFormula,ProvedAnnotatedFormula,Signature);
            OKSoFar *= WriteLPFormulaeFile(Options,Head,ProblemHead,EpsilonTerms,
RootAnnotatedFormula,ProvedAnnotatedFormula,Signature);
//----Write package file, which needs the directory name created in WriteLPProofFile
            OKSoFar *= WriteLPPackageFile(Options);
        }
        if (Options.GenerateDeduktiFiles) {
            OKSoFar *= WriteDKProofFile(Options,Head,ProblemHead,RootAnnotatedFormula,
ProvedAnnotatedFormula,Signature);
            OKSoFar *= WriteDKSignatureFile(Options,Head,ProblemHead,RootAnnotatedFormula,
ProvedAnnotatedFormula,Signature);
        }
    }

//----LambdaPi verification. Cannot force into this
    if (!GlobalInterrupted && OKSoFar && Options.CallLambdaPi) {
        QPRINTF(Options,2)("RECHECK: LambdaPi verification\n");
        fflush(stdout);
        OKSoFar *= LambdaPiVerification(Options);
        TaggingHead = Head;
        while (TaggingHead != NULL) {
            AddVerifiedTag(TaggingHead->AnnotatedFormula,Signature,"lambdapi");
            TaggingHead = TaggingHead->Next;
        }
    }

//----Dedukti verification. Cannot force into this
    if (!GlobalInterrupted && OKSoFar && Options.CallDedukti) {
        QPRINTF(Options,2)("RECHECK: Dedukti verification\n");
        fflush(stdout);
        OKSoFar *= DeduktiVerification(Options);
        TaggingHead = Head;
        while (TaggingHead != NULL) {
            AddVerifiedTag(TaggingHead->AnnotatedFormula,Signature,"dedukti");
            TaggingHead = TaggingHead->Next;
        }
    }

    if (GlobalInterrupted) {
        QPRINTF(Options,3)("STOPPED: User interrupt\n");
        QPRINTF(Options,3)("%% SZS status GaveUp\n");
    } else {
//----If the time limit is 0, nothing has been verified
        if (Options.TimeLimit > 0) {
            if (OKSoFar) {
                if (GlobalNotVerifiedSteps == 0) {
                    QPRINTF(Options,3)("SUCCESS: Verified\n");
                    QPRINTF(Options,3)("%% SZS status VerifiedGood\n");
                    if (Options.PrintVerifiedDerivation) {
                        QDO(Options,1,ReportVerification(Options,Head,CopyOfHead,Signature);)
                    }
                } else {
                    QPRINTF(Options,3)(" NOTICE: Not verified : %d not verified steps\n",
GlobalNotVerifiedSteps);
                    QPRINTF(Options,3)("%% SZS status Unknown : %d not verified steps\n",
GlobalNotVerifiedSteps);
                }
            } else {
                if (GlobalNotVerifiedSteps == 0) {
                    QPRINTF(Options,3)("FAILURE: Failed verification\n");
                    QPRINTF(Options,3)("%% SZS status VerifiedBad\n");
                } else {
                    QPRINTF(Options,3)(" NOTICE: Not verified : %d not verified steps\n",
GlobalNotVerifiedSteps);
                    QPRINTF(Options,3)("%% SZS status Unknown : %d not verified steps\n",
GlobalNotVerifiedSteps);
                }
            }
            QPRINTF(Options,2)("%% CPUTIME: %.2f\n",GetTotalCPUTime());
        }
    }
    fflush(stdout);

//----Free memory
//DEBUG printf("Start freeing\n");fflush(stdout);
//DEBUG PrintSignature(Signature);fflush(stdout);
    FreeRootList(&RootListHead,1,Signature);
//DEBUG printf("Freed root list\n");fflush(stdout);
    FreeListOfAnnotatedFormulae(&EpsilonTerms,Signature);
//DEBUG printf("Freed epsilon terms\n");fflush(stdout);
    FreeListOfAnnotatedFormulae(&Head,Signature);
//DEBUG printf("Freed solution\n");fflush(stdout);
    FreeListOfAnnotatedFormulae(&ProblemHead,Signature);
//DEBUG printf("Freed problem\n");fflush(stdout);
//DEBUG PrintSignature(Signature);fflush(stdout);

//----Currently not copied
//    FreeListOfAnnotatedFormulae(&CopyOfHead,Signature);
    FreeSignature(&Signature);
//DEBUG printf("Freed signature\n");fflush(stdout);

    GlobalAbnormalExit = 0;
    GlobalOptionsForExit = NULL;
    return(EXIT_SUCCESS);
}
//-------------------------------------------------------------------------------------------------
int GlobalInterrupted;
int GlobalNotVerifiedSteps;
int GlobalAbnormalExit;
OptionsType * GlobalOptionsForExit;
//-------------------------------------------------------------------------------------------------
