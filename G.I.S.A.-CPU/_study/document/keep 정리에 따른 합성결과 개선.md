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