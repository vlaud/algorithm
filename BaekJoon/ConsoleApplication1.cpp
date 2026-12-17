#include <iostream>
#include <tuple>

using namespace std;

#define endl '\n'

using int2 = tuple<int, int>;

enum COLOR
{
	WHITE,
	RED,
	BLUE
};

enum DIR
{
	NONE,
	RIGHT,
	LEFT,
	UP,
	DOWN
};

struct Pawn
{
	Pawn* prv, * nxt;
	DIR dir;
	int idx;
	Pawn() : prv(this), nxt(this), idx(-1), dir(DIR::NONE) {}
	Pawn(int dir, int idx) : prv(this), nxt(this), idx(idx), dir((DIR)dir) {}
};

/* 말 리스트 */
class PawnList
{
public:
	PawnList() :size(0), r(-1), c(-1), head(new Pawn()) {}

	~PawnList()
	{
		clear();
	}

	/// <summary>
	/// 위에 올라갈 말을 더함
	/// </summary>
	/// <param name="other">위에 올라갈 말. empty 처리됨</param>
	void operator +=(PawnList& other)
	{
		// 앞 뒤 연결
		head->prv->nxt = other.head->nxt;
		other.head->nxt->prv = head->prv;

		// 원형 연결
		other.head->prv->nxt = head;
		head->prv = other.head->prv;

		// 크기 더하기
		size += other.size;
		other.size = 0;

		// empty 처리
		other.head->nxt = other.head->prv = other.head;
	}

	void clear()
	{
		while (!empty()) pop_front();
		delete head;
	}

	void pop_front()
	{
		Pawn* p = remove(head->nxt);
		if (!p) return;
		delete p;
		--size;
	}

	void pop_back()
	{
		Pawn* p = remove(head->prv);
		if (!p) return;
		delete p;
		--size;
	}

	/// <summary>
	/// 
	/// </summary>
	/// <param name="dir">방향</param>
	/// <param name="idx">말의 번호</param>
	void push_front(int dir, int idx)
	{
		Pawn* p = new Pawn(dir, idx);
		insert(head, p);
		++size;
	}

	/// <summary>
	/// 
	/// </summary>
	/// <param name="dir">방향</param>
	/// <param name="idx">말의 번호</param>
	void push_back(int dir, int idx)
	{
		Pawn* p = new Pawn(dir, idx);
		insert(head->prv, p);
		++size;
	}

	void reverse()
	{
		Pawn* cur = head, * prv = nullptr, * nxt = nullptr;
		while (prv == nullptr || cur != head)
		{
			nxt = cur->nxt;
			prv = cur->prv;
			cur->prv = nxt;
			cur->nxt = prv;
			cur = nxt;
		}
	}


	void setcoord(int r, int c)
	{
		this->r = r;
		this->c = c;
	}

	int2 getcoord()
	{
		return { r,c };
	}

	void setdir(DIR dir)
	{
		head->nxt->dir = dir;
	}

	void reverseDir()
	{
		switch (head->nxt->dir)
		{
		case DIR::LEFT:
			setdir(DIR::RIGHT);
			break;
		case DIR::RIGHT:
			setdir(DIR::LEFT);
			break;
		case DIR::UP:
			setdir(DIR::DOWN);
			break;
		case DIR::DOWN:
			setdir(DIR::UP);
			break;
		}
	}

	DIR getdir()
	{
		return head->nxt->dir;
	}

	/// <summary>
	/// 말의 번호
	/// </summary>
	/// <returns></returns>
	int getfrontidx()
	{
		return head->nxt->idx;
	}
	bool empty() { return head->nxt == head; }

	int getsize() { return size; }
private:
	Pawn* head;
	int size, r, c;

private:
	void insert(Pawn* front, Pawn* back)
	{
		back->prv = front;
		back->nxt = front->nxt;

		if (front->nxt) front->nxt->prv = back;
		front->nxt = back;
	}

	Pawn* remove(Pawn* p)
	{
		if (empty()) return nullptr;
		p->prv->nxt = p->nxt;
		if (p->nxt) p->nxt->prv = p->prv;
		return p;
	}
};

/* 그리드 */
struct Grid
{
	COLOR color;
	PawnList* list;
	Grid() : color(COLOR::BLUE), list(nullptr) {}
};

PawnList* pawnlist[10];
Grid board[14][14]; // 0번과 13번은 범위 밖이므로 파란색, 범위 밖의 경우는 파란색과 동일
int n, k;

int2 getnext(int r, int c, DIR dir)
{
	switch (dir)
	{
	case DIR::LEFT:
		c--;
		break;

	case DIR::RIGHT:
		c++;
		break;

	case DIR::UP:
		r--;
		break;

	case DIR::DOWN:
		r++;
		break;
	}

	return { r,c };
}

/// <summary>
///
/// </summary>
/// <param name="cur">Pawnlist 배열의 말</param>
bool boardAction(int& idx, PawnList* cur)
{
	DIR dir = cur->getdir();
	auto [r, c] = cur->getcoord();
	if (dir == DIR::NONE) return false; // 비어있음

	auto [nr, nc] = getnext(r, c, dir);

	switch (board[nr][nc].color)
	{
	case COLOR::WHITE:
		if (board[nr][nc].list == nullptr)
		{
			cur->setcoord(nr, nc);
			board[nr][nc].list = cur;
		}
		else
		{
			// cur은 없어지므로 setcoord 불필요
			*board[nr][nc].list += *cur; // cur를 위로. cur은 empty 처리됨
			if (board[nr][nc].list->getsize() >= 4) return true;
		}
		board[r][c].list = nullptr; // 보드 위 말은 없어짐
		break;

	case COLOR::RED:
		cur->reverse(); // 먼저 현재 리스트 리버스
		pawnlist[idx] = nullptr;
		pawnlist[cur->getfrontidx()] = cur;
		if (board[nr][nc].list == nullptr)
		{
			cur->setcoord(nr, nc);
			board[nr][nc].list = cur;
		}
		else
		{
			*board[nr][nc].list += *cur; // cur를 위로. cur은 empty 처리됨
			if (board[nr][nc].list->getsize() >= 4) return true;
		}
		board[r][c].list = nullptr; // 보드 위 말은 없어짐
		break;

	case COLOR::BLUE:
		cur->reverseDir();
		dir = cur->getdir();
		auto [nr, nc] = getnext(r, c, dir);

		if (board[nr][nc].color == COLOR::BLUE) break;
		if (boardAction(idx, cur)) return true;
		break;
	}

	return false;
}

int playgame()
{
	int limit = 1001;
	int t = 1;
	while (t < limit)
	{
		// 모든 말 순회
		for (int i = 0; i < k; i++)
		{
			if (!pawnlist[i] || pawnlist[i]->empty()) continue; // 비어있거나 맨 밑의 말이 아니면 스킵

			if (boardAction(i, pawnlist[i])) return t;
		}
		t++;
	}

	return -1;
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);

	cin >> n >> k;

	for (int i = 1; i <= n; i++)
	{
		// n+1번은 범위 밖이므로 파란색, 범위 밖의 경우는 파란색과 동일
		board[n + 1][i].color = board[i][n + 1].color = COLOR::BLUE;
		for (int j = 1; j <= n; j++)
		{
			int c;
			cin >> c;
			board[i][j].color = (COLOR)c;
		}
	}

	for (int i = 0; i < k; i++)
	{
		int r, c, dir;
		cin >> r >> c >> dir;

		// 이미 좌표에 말이 있다
		if (board[r][c].list != nullptr)
		{
			board[r][c].list->push_back(dir, i);
			if (board[r][c].list->getsize() == 4)
			{
				cout << 0;
				return 0;
			}
			continue;
		}

		pawnlist[i] = new PawnList();
		board[r][c].list = pawnlist[i]; // 해당 좌표의 말 리스트 설정
		board[r][c].list->setcoord(r, c); // 말 리스트의 좌표 설정
		board[r][c].list->push_back(dir, i);
	}

	cout << playgame();
	return 0;
}