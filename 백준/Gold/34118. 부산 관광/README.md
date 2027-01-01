# [Gold II] 부산 관광 - 34118 

[문제 링크](https://acmicpc.net/problem/34118) 

### 성능 요약

메모리: 18060 KB, 시간: 12 ms, 언어: C++17, 점수: 100점

### 분류

많은 조건 분기, 다이나믹 프로그래밍

### 제출 일자

2026년 12월 07일 17:30:13

### 문제 설명

<p>부산광역시는 관광객의 교통 이용 편의를 위하여 다음 네 종류의 <strong>교통 티켓</strong>을 판매한다.</p>

<table class="table table-bordered th-center">
<thead>
<tr>
<th>구분</th>
<th>사용 인원</th>
<th>유효 기간</th>
<th>가격</th>
<th>비고</th>
</tr>
</thead>
<tbody>
<tr>
<td>1일권</td>
<td>$1$ 명</td>
<td>구매한 날 <strong>당일 1일</strong></td>
<td>$p_1$</td>
<td>유효 기간 내에 구매한 사람 본인만 교통 이용 가능</td>
</tr>
<tr>
<td>3일권</td>
<td>$1$ 명</td>
<td>구매한 날을 포함한 <strong>연속 3일</strong></td>
<td>$p_3$</td>
<td>유효 기간 내에 구매한 사람 본인만 교통 이용 가능</td>
</tr>
<tr>
<td>5일권</td>
<td>$1$ 명</td>
<td>구매한 날을 포함한 <strong>연속 5일</strong></td>
<td>$p_5$</td>
<td>유효 기간 내에 구매한 사람 본인만 교통 이용 가능</td>
</tr>
<tr>
<td>묶음권</td>
<td>$2$ 명</td>
<td>구매한 날을 포함한 <strong>연속 4일</strong></td>
<td>$p_{\text{pair}}$</td>
<td>유효 기간 내에 두 사람 모두 교통 이용 가능</td>
</tr>
</tbody>
</table>

<p>모든 티켓은 <strong>구매 즉시 효력이 발생</strong>하며, 표에 명시된 기간 동안 매일 교통을 이용할 수 있다. 물론, 티켓을 보유하고 있는 채로 교통을 이용하지 않아도 되고, 유효한 티켓을 동시에 여러 장 보유해도 되고, 티켓의 유효 기간이 $N$일간의 관광 일정 이후에 끝나도 무방하다. 그리고 $p_1 ≤ p_3 ≤ p_5$가 <strong>항상 성립하는 것은 아님</strong>에 유의하라.</p>

<p>한국이와 정올이는 부산에서 $N$일간 같이 머무른다. 하지만, 둘은 각각 자신만의 관광 일정을 세워두어 각 날마다 자신이 관광을 진행할지의 여부를 결정해 두었다. 관광 일정을 소화하기 위해서는 두 사람 모두 <strong>관광을 진행하는 날마다</strong> 적어도 한 장의 유효한 티켓(묶음권 포함)을 보유해야 한다.</p>

<hr>
<p>예를 들어, $N = 9$이고, $p_1 = 3$, $p_3 = 7$, $p_5 = 12$, $p_{\text{pair}} = 15$이고, 한국이와 정올이 각각의 일정이 아래와 같은 경우를 고려해 보자.</p>

<table class="table table-bordered th-center td-center table-center-50">
<thead>
<tr>
<th>날짜</th>
<th>$1$</th>
<th>$2$</th>
<th>$3$</th>
<th>$4$</th>
<th>$5$</th>
<th>$6$</th>
<th>$7$</th>
<th>$8$</th>
<th>$9$</th>
</tr>
</thead>
<tbody>
<tr>
<td>한국</td>
<td>X</td>
<td>O</td>
<td>O</td>
<td>X</td>
<td>O</td>
<td>O</td>
<td>O</td>
<td>X</td>
<td>O</td>
</tr>
<tr>
<td>정올</td>
<td>O</td>
<td>O</td>
<td>X</td>
<td>X</td>
<td>X</td>
<td>O</td>
<td>O</td>
<td>O</td>
<td>X</td>
</tr>
</tbody>
</table>

<p>1일권만 사용하면 총 $11$(관광 일수) $\times$ $3$ (1일권 가격) $= 33$의 비용이 든다.</p>

<p>하지만, 만약 두 사람이 <strong>5일차-8일차</strong> 동안 묶음권 $1$장을 공유하면 총 $30$의 비용만 소모된다.</p>

<p>심지어 한국이가 <strong>5일차-7일차</strong>, 정올이는 <strong>6일차-8일차</strong>를 각각 3일권으로 구입하면 총 비용이 $29$로 더 절약된다.</p>

<p>한국이의 일정을 나타내는 문자열 $A = A_1 A_2 \cdots A_N$와 정올이의 일정을 나타내는 문자열 $B = B_1 B_2 \cdots B_N$가 날짜 $i$ ($1 ≤ i ≤ N$)에 대해</p>

<ul>
<li>한국이가 관광을 진행하면 $A_i = 1$, 아니면 $A_i = 0$</li>
<li>정올이가 관광을 진행하면 $B_i = 1$, 아니면 $B_i = 0$</li>
</ul>

<p>의 형태로 주어질 때, 두 사람 모두 관광을 진행하는 날마다 적어도 한 장의 유효한 교통 티켓(묶음권 포함)을 보유하도록 하기 위해 필요한 최소 비용을 계산하는 프로그램을 작성하라.</p>

### 입력 

 <p>첫 번째 줄에 부산에 머무르는 기간을 나타내는 정수 $N$이 주어진다.</p>

<p>두 번째 줄에 한국이의 관광 일정을 나타내는 문자열 $A$가 주어진다.</p>

<p>세 번째 줄에 정올이의 관광 일정을 나타내는 문자열 $B$가 주어진다.</p>

<p>네 번째 줄에 $p_1 , p_3 , p_5 , p_{\text{pair}}$가 공백을 사이에 두고 주어진다.</p>

### 출력 

 <p>첫 번째 줄에 최소 비용을 나타내는 정수를 출력한다.</p>

### 서브태스크

<div class="table-responsive"><table class="table table-bordered td-middle subtask-table" style="width: 100%;"><thead><tr><th style="width: 5%;">번호</th><th style="width: 5%;">배점</th><th style="width: 90%;">제한</th></tr></thead><tbody><tr data-subtask-id="1"><td>1</td><td>6</td><td class="subtask-body"><p>$p_1 = 1$이고, $p_3 = p_5 = p_{\text{pair}} = 10\, 000$</p>
</td></tr><tr data-subtask-id="2"><td>2</td><td>12</td><td class="subtask-body"><p>$p_{\text{pair}} = 1$이고, $p_1 = p_3 = p_5 = 10\, 000$.</p>
</td></tr><tr data-subtask-id="3"><td>3</td><td>16</td><td class="subtask-body"><p>모든 $i$ ($1 ≤ i ≤ N$)에 대해 $A_i = B_i = 1$.</p>
</td></tr><tr data-subtask-id="4"><td>4</td><td>24</td><td class="subtask-body"><p>모든 $i$ ($1 ≤ i ≤ N$)에 대해 $B_i = 0$.</p>
</td></tr><tr data-subtask-id="5"><td>5</td><td>42</td><td class="subtask-body"><p>추가 제약 조건 없음</p>
</td></tr></tbody></table></div>

