#include "aria.h"

typedef struct { char *buf; size_t len; } CurlBuf;

static size_t curl_write_cb(void *data, size_t sz, size_t nmemb, void *userp) {
    size_t total = sz * nmemb;
    CurlBuf *b = userp;
    char *tmp = realloc(b->buf, b->len + total + 1);
    if (!tmp) return 0;
    b->buf = tmp;
    memcpy(b->buf + b->len, data, total);
    b->len += total;
    b->buf[b->len] = '\0';
    return total;
}

static char *json_escape_dup(const char *src) {
    size_t len = strlen(src);
    char *dst = malloc(len * 2 + 1);
    if (!dst) return NULL;

    size_t j = 0;
    for (size_t i = 0; src[i]; i++) {
        if (src[i] == '"' || src[i] == '\\') {
            dst[j++] = '\\';
            dst[j++] = src[i];
        } else if (src[i] == '\n') {
            dst[j++] = '\\';
            dst[j++] = 'n';
        } else if (src[i] == '\t') {
            dst[j++] = '\\';
            dst[j++] = 't';
        } else if (src[i] == '\r') {
            dst[j++] = '\\';
            dst[j++] = 'r';
        } else {
            dst[j++] = src[i];
        }
    }
    dst[j] = '\0';
    return dst;
}

static int extract_json_string(const char *json, const char *field,
                               char *out, size_t outsz) {
    char needle[64];
    const char *q;
    size_t i = 0;

    if (outsz == 0) return 0;
    snprintf(needle, sizeof(needle), "\"%s\":", field);
    q = strstr(json, needle);
    if (!q) return 0;
    q = strchr(q + strlen(needle), '"');
    if (!q) return 0;
    q++;

    while (*q && *q != '"' && i < outsz - 1) {
        if (*q == '\\' && *(q + 1)) {
            q++;
            if      (*q == 'n') out[i++] = '\n';
            else if (*q == 't') out[i++] = '\t';
            else if (*q == 'r') out[i++] = '\r';
            else                out[i++] = *q;
        } else {
            out[i++] = *q;
        }
        q++;
    }
    out[i] = '\0';
    return i > 0;
}

static void extract_text(const char *json, char *out, size_t outsz) {
    if (extract_json_string(json, "text", out, outsz)) return;
    if (extract_json_string(json, "response", out, outsz)) return;
    if (extract_json_string(json, "content", out, outsz)) return;
    snprintf(out, outsz, "...");
}

static char *post_json(const char *url, struct curl_slist *hdrs,
                       const char *body, long timeout_secs) {
    CURL *curl = curl_easy_init();
    CurlBuf resp = {NULL, 0};
    CURLcode res;

    if (!curl) {
        curl_slist_free_all(hdrs);
        return NULL;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, hdrs);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, curl_write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &resp);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, timeout_secs);

    res = curl_easy_perform(curl);

    curl_slist_free_all(hdrs);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK || !resp.buf) {
        free(resp.buf);
        return NULL;
    }

    return resp.buf;
}

static char *response_text_dup(char *resp_json) {
    size_t outsz;
    char *text;

    if (!resp_json) return NULL;
    outsz = strlen(resp_json) + 1;
    text = malloc(outsz);
    if (!text) {
        free(resp_json);
        return NULL;
    }

    extract_text(resp_json, text, outsz);
    free(resp_json);
    return text;
}

static char *call_anthropic(const char *system_prompt, const char *user_msg,
                            int max_tokens, long timeout_secs) {
    const char *api_key = getenv("ANTHROPIC_API_KEY");
    const char *url = getenv("ANTHROPIC_API_URL");
    char *safe_sys;
    char *safe_msg;
    char *body;
    char *resp_json;
    struct curl_slist *hdrs = NULL;
    char auth_hdr[512];
    char x_api_hdr[512];
    size_t body_cap;

    if (!api_key || api_key[0] == '\0') return NULL;
    if (!url || url[0] == '\0')
        url = "http://localhost:6655/anthropic/v1/messages";

    safe_sys = json_escape_dup(system_prompt);
    safe_msg = json_escape_dup(user_msg);
    if (!safe_sys || !safe_msg) {
        free(safe_sys);
        free(safe_msg);
        return NULL;
    }

    body_cap = strlen(safe_sys) + strlen(safe_msg) + 256;
    body = malloc(body_cap);
    if (!body) {
        free(safe_sys);
        free(safe_msg);
        return NULL;
    }

    snprintf(body, body_cap,
        "{\"model\":\"claude-haiku-4-5-20251001\","
        "\"max_tokens\":%d,"
        "\"system\":\"%s\","
        "\"messages\":[{\"role\":\"user\",\"content\":\"%s\"}]}",
        max_tokens, safe_sys, safe_msg);

    snprintf(auth_hdr, sizeof(auth_hdr), "Authorization: Bearer %s", api_key);
    snprintf(x_api_hdr, sizeof(x_api_hdr), "x-api-key: %s", api_key);
    hdrs = curl_slist_append(hdrs, "Content-Type: application/json");
    hdrs = curl_slist_append(hdrs, "anthropic-version: 2023-06-01");
    hdrs = curl_slist_append(hdrs, auth_hdr);
    hdrs = curl_slist_append(hdrs, x_api_hdr);

    resp_json = post_json(url, hdrs, body, timeout_secs);
    free(body);
    free(safe_sys);
    free(safe_msg);

    return response_text_dup(resp_json);
}

static char *call_ollama(const char *system_prompt, const char *user_msg,
                         int max_tokens, long timeout_secs) {
    const char *model = getenv("OLLAMA_MODEL");
    const char *url = getenv("OLLAMA_API_URL");
    char *safe_sys;
    char *safe_msg;
    char *body;
    char *resp_json;
    struct curl_slist *hdrs = NULL;
    size_t body_cap;

    if (!model || model[0] == '\0') return NULL;
    if (!url || url[0] == '\0')
        url = "http://127.0.0.1:11434/api/generate";

    safe_sys = json_escape_dup(system_prompt);
    safe_msg = json_escape_dup(user_msg);
    if (!safe_sys || !safe_msg) {
        free(safe_sys);
        free(safe_msg);
        return NULL;
    }

    body_cap = strlen(model) + strlen(safe_sys) + strlen(safe_msg) + 256;
    body = malloc(body_cap);
    if (!body) {
        free(safe_sys);
        free(safe_msg);
        return NULL;
    }

    snprintf(body, body_cap,
        "{\"model\":\"%s\","
        "\"system\":\"%s\","
        "\"prompt\":\"%s\","
        "\"stream\":false,"
        "\"options\":{\"num_predict\":%d}}",
        model, safe_sys, safe_msg, max_tokens);

    hdrs = curl_slist_append(hdrs, "Content-Type: application/json");
    resp_json = post_json(url, hdrs, body, timeout_secs);

    free(body);
    free(safe_sys);
    free(safe_msg);

    return response_text_dup(resp_json);
}

static int ai_is_configured(void) {
    const char *api_key = getenv("ANTHROPIC_API_KEY");
    const char *ollama_model = getenv("OLLAMA_MODEL");

    return (api_key && api_key[0] != '\0')
        || (ollama_model && ollama_model[0] != '\0');
}

static char *call_ai(const char *system_prompt, const char *user_msg,
                     int max_tokens, long timeout_secs) {
    char *resp = call_ollama(system_prompt, user_msg, max_tokens, timeout_secs);
    if (resp) return resp;
    return call_anthropic(system_prompt, user_msg, max_tokens, timeout_secs);
}

void aria_hint(const char *bad_cmd, const char *lesson_goal) {
    char prompt[1024];
    char *hint;

    if (!ai_is_configured()) return;

    snprintf(prompt, sizeof(prompt),
        "Goal: %s. Player typed: %s",
        lesson_goal, bad_cmd);

    hint = call_ai(
        "You are ARIA, a ship AI in a Unix terminal learning game. "
        "The player typed a wrong or irrelevant command. "
        "Reply in ONE short sentence, in character, nudging them toward the goal. "
        "Never reveal the exact answer. No emojis. Do not address the player as Captain or any title.",
        prompt,
        60,
        8L);

    if (!hint) {
        printf(DIM "  [hint unavailable]\n" RESET);
        return;
    }

    if (hint[0])
        printf(MAGENTA "  ARIA: " RESET "%s\n\n", hint);
    free(hint);
}

/* ── QUIZ ─────────────────────────────────────────────────────────────────── */

/* read the TEST history file into a buffer */
static char *read_history_file(void) {
    char path[600];
    snprintf(path, sizeof(path), "%s/masterji_workspace/TEST_aria_history.txt",
             getenv("HOME"));
    int fd = open(path, O_RDONLY);
    if (fd < 0) return NULL;
    char *buf = malloc(8192);
    if (!buf) { close(fd); return NULL; }
    int n = read(fd, buf, 8191);
    close(fd);
    if (n <= 0) { free(buf); return NULL; }
    buf[n] = '\0';
    return buf;
}

typedef struct {
    char question[512];
    char options[4][256];
    int  correct;        /* 0-3 index */
    char topic[128];     /* for weak spot report */
} QuizQuestion;

/* parse Claude's response into QuizQuestion array
   expected format per question:
   Q: <question text>
   A) <option>
   B) <option>
   C) <option>
   D) <option>
   ANS: <A/B/C/D>
   TOPIC: <topic>
   ---
*/
static int parse_quiz(const char *raw, QuizQuestion *qs, int max) {
    int count = 0;
    const char *p = raw;
    while (*p && count < max) {
        QuizQuestion q = {0};
        /* find Q: */
        const char *qstart = strstr(p, "Q:");
        if (!qstart) break;
        qstart += 2;
        while (*qstart == ' ') qstart++;
        const char *qend = strchr(qstart, '\n');
        if (!qend) break;
        int qlen = (int)(qend - qstart);
        if (qlen >= (int)sizeof(q.question)) qlen = sizeof(q.question) - 1;
        strncpy(q.question, qstart, qlen);
        q.question[qlen] = '\0';
        p = qend + 1;

        /* find A) B) C) D) */
        const char *labels[] = {"A)", "B)", "C)", "D)"};
        int ok = 1;
        for (int i = 0; i < 4; i++) {
            const char *ostart = strstr(p, labels[i]);
            if (!ostart) { ok = 0; break; }
            ostart += 2;
            while (*ostart == ' ') ostart++;
            const char *oend = strchr(ostart, '\n');
            if (!oend) oend = ostart + strlen(ostart);
            int olen = (int)(oend - ostart);
            if (olen >= (int)sizeof(q.options[i])) olen = sizeof(q.options[i]) - 1;
            strncpy(q.options[i], ostart, olen);
            q.options[i][olen] = '\0';
            p = oend + 1;
        }
        if (!ok) { p++; continue; }

        /* find ANS: */
        const char *ans = strstr(p, "ANS:");
        if (!ans) { p++; continue; }
        ans += 4;
        while (*ans == ' ') ans++;
        q.correct = (*ans >= 'A' && *ans <= 'D') ? (*ans - 'A') : 0;
        p = ans + 1;

        /* find TOPIC: */
        const char *topic = strstr(p, "TOPIC:");
        if (topic) {
            topic += 6;
            while (*topic == ' ') topic++;
            const char *tend = strchr(topic, '\n');
            if (!tend) tend = topic + strlen(topic);
            int tlen = (int)(tend - topic);
            if (tlen >= (int)sizeof(q.topic)) tlen = sizeof(q.topic) - 1;
            strncpy(q.topic, topic, tlen);
            q.topic[tlen] = '\0';
            p = tend + 1;
        }

        qs[count++] = q;

        /* skip separator */
        const char *sep = strstr(p, "---");
        if (sep) p = sep + 3;
    }
    return count;
}

void aria_quiz(void) {
    write(STDOUT_FILENO, "\033[2J\033[H", 7);
    show_face();
    typewrite(CYAN, "Initializing knowledge assessment protocol.");
    pause_ms(600);
    typewrite(CYAN, "Generating 10 questions from your command history...");
    pause_ms(400);
    printf(DIM "  (this may take a few seconds)\n\n" RESET);
    fflush(stdout);

    /* read history */
    char *history = read_history_file();
    if (!history) {
        printf(RED "  ERROR: TEST_aria_history.txt not found.\n" RESET);
        printf(DIM "  Run: make reset && ./masterji play first.\n\n" RESET);
        return;
    }

    /* build prompt */
    char prompt[9000];
    snprintf(prompt, sizeof(prompt),
        "You are generating a Unix command quiz based on this command history:\\n%s\\n\\n"
        "Generate EXACTLY 10 MCQ questions. Mix: 6 conceptual questions and 4 output-based questions "
        "(show a fake terminal output snippet and ask what command produced it, or what the output means).\\n"
        "Format EACH question EXACTLY like this (no deviation):\\n"
        "Q: <question text>\\n"
        "A) <option>\\n"
        "B) <option>\\n"
        "C) <option>\\n"
        "D) <option>\\n"
        "ANS: <A or B or C or D>\\n"
        "TOPIC: <short topic name like 'grep' or 'file navigation' or 'vi editor'>\\n"
        "---\\n"
        "Make questions varied across all chapters. Make wrong options plausible.",
        history);
    free(history);

    const char *sys = "You are a Unix quiz generator. Output ONLY the formatted questions, nothing else. No intro text, no commentary.";

    char *raw = call_ai(sys, prompt, 2048, 30L);
    if (!raw) {
        printf(RED "  ARIA: Quiz generation failed — API unavailable.\n\n" RESET);
        return;
    }

    QuizQuestion qs[10];
    int total = parse_quiz(raw, qs, 10);
    free(raw);

    if (total < 3) {
        printf(RED "  ARIA: Could not parse enough questions. Try again.\n\n" RESET);
        return;
    }

    /* run quiz */
    write(STDOUT_FILENO, "\033[2J\033[H", 7);
    show_face();
    printf(CYAN BOLD "  ══  ARIA KNOWLEDGE ASSESSMENT  ══\n\n" RESET);
    printf(DIM "  %d questions  ·  5 XP per correct answer  ·  type A / B / C / D\n\n" RESET, total);
    pause_ms(800);

    int score = 0;
    int wrong_idx[10];
    int wrong_count = 0;

    for (int i = 0; i < total; i++) {
        printf(CYAN "  Q%d: " RESET "%s\n\n", i + 1, qs[i].question);
        printf("    " YELLOW "A)" RESET " %s\n", qs[i].options[0]);
        printf("    " YELLOW "B)" RESET " %s\n", qs[i].options[1]);
        printf("    " YELLOW "C)" RESET " %s\n", qs[i].options[2]);
        printf("    " YELLOW "D)" RESET " %s\n\n", qs[i].options[3]);

        char input[16];
        char ans = 0;
        while (1) {
            printf(BOLD "  your answer > " RESET);
            fflush(stdout);
            if (!fgets(input, sizeof(input), stdin)) { save_progress(); exit(0); }
            input[strcspn(input, "\n")] = '\0';
            trim(input);
            if (input[0] >= 'a' && input[0] <= 'd') input[0] -= 32; /* lowercase to upper */
            if (input[0] >= 'A' && input[0] <= 'D') { ans = input[0]; break; }
            printf(DIM "  Enter A, B, C or D\n" RESET);
        }

        int chosen = ans - 'A';
        if (chosen == qs[i].correct) {
            printf(GREEN "  ✓ Correct!  +5 XP\n\n" RESET);
            score++;
        } else {
            printf(RED "  ✗ Wrong.  " RESET DIM "Correct answer: %c) %s\n\n" RESET,
                   'A' + qs[i].correct, qs[i].options[qs[i].correct]);
            wrong_idx[wrong_count++] = i;
        }
        pause_ms(400);
    }

    /* XP reward */
    int xp_earned = score * 5;
    int prev_xp   = prog.xp;
    prog.xp += xp_earned;
    save_progress();

    /* results screen */
    write(STDOUT_FILENO, "\033[2J\033[H", 7);
    show_face();
    printf(CYAN BOLD "  ══  ASSESSMENT COMPLETE  ══\n\n" RESET);
    printf("  Score : " BOLD "%d / %d\n" RESET, score, total);
    printf("  XP    : " GREEN BOLD "+%d XP\n\n" RESET, xp_earned);
    print_xp_bar(prev_xp, prog.xp);
    printf("\n");

    /* weak spots report */
    printf(DIM "  ─────────────────────────────────────────\n" RESET);
    if (wrong_count == 0) {
        printf(GREEN "  Perfect score! No weak spots detected.\n" RESET);
        typewrite(MAGENTA, "Impressive. Your Unix knowledge is solid.");
    } else {
        printf(YELLOW "  WEAK SPOTS REPORT\n\n" RESET);
        for (int i = 0; i < wrong_count; i++) {
            int qi = wrong_idx[i];
            printf(RED "  ✗ " RESET "Topic: " YELLOW "%s\n" RESET, qs[qi].topic);
            printf(DIM "    Q: %s\n" RESET, qs[qi].question);
            printf(DIM "    Correct: %c) %s\n\n" RESET,
                   'A' + qs[qi].correct, qs[qi].options[qs[qi].correct]);
        }
        printf(DIM "  ─────────────────────────────────────────\n\n" RESET);

        /* AI-generated personalised advice */
        printf(CYAN "  ARIA: Analysing your weak spots...\n\n" RESET);
        fflush(stdout);

        char weak_topics[512] = {0};
        for (int i = 0; i < wrong_count; i++) {
            strncat(weak_topics, qs[wrong_idx[i]].topic,
                    sizeof(weak_topics) - strlen(weak_topics) - 2);
            if (i < wrong_count - 1) strncat(weak_topics, ", ", 2);
        }

        char advice_prompt[1024];
        snprintf(advice_prompt, sizeof(advice_prompt),
            "A Unix student got these topics wrong in a quiz: %s. "
            "Give 2-3 short, direct sentences of advice on what to review. "
            "Stay in character as ARIA the ship AI. Be encouraging but honest.",
            weak_topics);

        char *advice = call_ai(
            "You are ARIA, a ship AI in a Unix learning game. Give brief study advice.",
            advice_prompt,
            180,
            8L);
        if (advice) {
            printf(MAGENTA "  ARIA: " RESET "%s\n\n", advice);
            free(advice);
        }
    }

    printf(DIM "\n  [ press enter to exit ]\n" RESET);
    fflush(stdout);
    { int c; while ((c = getchar()) != '\n' && c != EOF); }
}
