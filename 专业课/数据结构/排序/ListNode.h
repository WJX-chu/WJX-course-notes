typedef int Rank;
#define ListNodePosi(T) ListNode<T>*

template<typename T>struct ListNode
{
	T data;
	ListNode* pred;
	ListNode* succ;

	ListNode()
	{
		pred = nullptr;
		succ = nullptr;
	};

	ListNode(T e, ListNode* p = NULL, ListNode* s = NULL) :data(e), pred(p), succ(s) {};

	ListNode* insertAsPred(T const& e) 
	{
		ListNode* x = new ListNode(e, pred, this);
		pred->succ = x;
		pred = x;
		return x;
	};

	ListNode* insertAsSucc(T const& e)
	{
		ListNode* x = new ListNode(e, this, succ);
		succ->pred = x;
		succ = x;
		return x;
	};
};

