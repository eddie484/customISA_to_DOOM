![[Pasted image 20261204105514.png]]
커밋 시점 코드의 합성결과.
Fitter ALMs: 7,061 (15%)
1 data inputs: 4,739
clk Setup Slack (Fmax): +0.008 ns (100.08 MHz)

![[Pasted image 20261204105530.png]]
중복된 half adder/full adder 때문에 keep이 없는 ha/fa가 사용된 문제를 수정한 버전.
Fitter ALMs: 7,649 (16%)
1 data inputs: 5,806
clk Setup Slack (Fmax): +0.213 ns (102.18 MHz)

![[Pasted image 20261204115637.png]]
곱셈기의 무의미한 keep 정리
Fitter ALMs: 5,902 (13%)
1 data inputs: 2,404
clk Setup Slack (Fmax): +0.074 ns (100.75 MHz)

![[Pasted image 20261204144720.png]]
CPU의 critical path인 나눗셈기, 가산기 경로의 무의미한 keep을 정리해 속도를 올렸다.
Fitter ALMs: 5,524 (12%)
1 data inputs: 1,635
clk Setup Slack (Fmax): +1.061 ns (111.87 MHz)

![[Pasted image 20261204162853.png]]
곱셈기, shifter 및 파이프라인의 나머지 keep을 정리해 무의미한 keep 정리 마무리.
Fitter ALMs: 5,297 (11%)
1 data inputs: 726
clk Setup Slack (Fmax): +1.345 ns (115.54 MHz)

![[Pasted image 20261204221417.png]]
곱셈기의 ppacc 중 tree_level_1 일부에 연산 와이어가 사용되었는데 그 와이어의 keep까지 빠져 연산 로직이 뭉개졌던 문제 수정, imem의 출력에는 ram 출력을 받아오는 와이어에 keep이 붙은 것을 놓쳤던 문제 수정.
수치상으로는 clk Setup Slack (Fmax)이 +0.993 ns (111.02 MHz) 로 이전보다 줄었지만,

```
; 0.993 ; GISA_CPU_module|E|ALU_module|div_module|r_sum[0]  ; GISA_CPU_module|E|ALU_module|div_module|quotient_out[31] ; clk          ; clk         ; 10.000       ; -0.075     ; 8.991      ; Slow fix4a 0C Model             ;

; 1.022 ; GISA_CPU_module|E|ALU_module|div_module|r_sum[28] ; GISA_CPU_module|E|ALU_module|div_module|quotient_out[31] ; clk          ; clk         ; 10.000       ; -0.070     ; 8.967      ; Slow fix4a 0C Model             ;

; 1.030 ; GISA_CPU_module|E|ALU_module|div_module|r_sum[30] ; GISA_CPU_module|E|ALU_module|div_module|quotient_out[31] ; clk          ; clk         ; 10.000       ; -0.074     ; 8.955      ; Slow fix4a 0C Model             ;

; 1.031 ; GISA_CPU_module|E|ALU_module|div_module|r_sum[28] ; GISA_CPU_module|E|ALU_module|div_module|quotient_out[31] ; clk          ; clk         ; 10.000       ; -0.070     ; 8.958      ; Slow fix4a 0C Model             ;

; 1.039 ; GISA_CPU_module|E|ALU_module|div_module|r_sum[28] ; GISA_CPU_module|E|ALU_module|div_module|quotient_out[31] ; clk          ; clk         ; 10.000       ; -0.070     ; 8.950      ; Slow fix4a 0C Model             ;

; 1.039 ; GISA_CPU_module|E|ALU_module|div_module|r_sum[0]  ; GISA_CPU_module|E|ALU_module|div_module|quotient_out[25] ; clk          ; clk         ; 10.000       ; -0.082     ; 8.940      ; Slow fix4a 0C Model             ;

; 1.047 ; GISA_CPU_module|E|ALU_module|div_module|r_sum[30] ; GISA_CPU_module|E|ALU_module|div_module|quotient_out[31] ; clk          ; clk         ; 10.000       ; -0.074     ; 8.938      ; Slow fix4a 0C Model             ;

; 1.053 ; GISA_CPU_module|E|ALU_module|div_module|r_sum[14] ; GISA_CPU_module|E|ALU_module|div_module|quotient_out[31] ; clk          ; clk         ; 10.000       ; -0.060     ; 8.946      ; Slow fix4a 0C Model             ;

; 1.068 ; GISA_CPU_module|E|ALU_module|div_module|r_sum[28] ; GISA_CPU_module|E|ALU_module|div_module|quotient_out[25] ; clk          ; clk         ; 10.000       ; -0.077     ; 8.916      ; Slow fix4a 0C Model             ;

; 1.072 ; GISA_CPU_module|E|ALU_module|div_module|r_sum[0]  ; GISA_CPU_module|E|ALU_module|div_module|quotient_out[25] ; clk          ; clk         ; 10.000       ; -0.082     ; 8.907      ; Slow fix4a 0C Model             ;
```

을 보면 critical path는 이번 수정과 무관한 나눗셈 모듈이다. 따라서 합성 과정에서 생긴 변동 때문에 생긴 손해라고 생각된다.

