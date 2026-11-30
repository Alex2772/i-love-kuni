cd /var/home/alex2772/CLionProjects/i-love-kuni
L="systemd-run --user --scope -q -p MemoryMax=24G -p MemorySwapMax=0"
$L python3 /tmp/claude-1000/-var-home-alex2772-CLionProjects-i-love-kuni/2e84182c-1aaa-4109-ae30-7295192f335d/scratchpad/measure_base.py build ch1/Bell.cpp
$L python3 /tmp/claude-1000/-var-home-alex2772-CLionProjects-i-love-kuni/2e84182c-1aaa-4109-ae30-7295192f335d/scratchpad/measure.py build ch1/Bell.cpp
