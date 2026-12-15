#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
        int nelem;
	BSNode<T>* root;

	BSNode<T>* search(BSNode<T>* n, T e) const{
		if(n == nullptr){
			throw std::runtime_error("Elemento no encontrado");
		}else if(n->elem < e){
			return search(n->right, e);
		}else if(n->elem > e){
			return search(n->right, e);
		}
		return n;
	}

	BSNode<T>* insert(BSNode<T>* n, T e) const{
                if(n == nullptr){
			return new BSNode<T>(e);
                }else if(n->elem == e){
			throw std::runtime_error("Elemento duplicado");
                }else if(n->elem < e){
                        n->right = insert(n->right, e);
                }else{
			n->left = insert(n->left, e);
		}
                return n;
        }

	void print_inorder(std::ostream &out, BSNode<T>* n) const{
		if(n != nullptr){
			print_inorder(out, n->left);
			out<<n->elem<<"";
			print_inorder(out, n->rigth);
		}
	}

	BSNode<T>* remove(BSNode<T>* n, T e) const{
                if(n == nullptr){
                        throw std::runtime_error("Elemento no encontrado");
                }else if(n->elem < e){
                        n->right = remove(n->right, e);
                }else if(n->elem > e){
                        n->left = remove(n->right, e);
                }else if(n->left != nullptr && n->right != nullptr){
			n->elem = max(n->left);
			n->left = remove_max(n->left);
		}else{
			BSNode<T>* hijo = (n->left != nullptr) ? n->left : n->right;
			delete n;
			return hijo;
		}
        	return n;
	}

	T max(BSNode<T>* n) const{
		if(n == nullptr){
			throw std::runtime_error("Arbol vacio");
		}else if(n->right != nullptr){
			return max(n->right);
		}
		return n->elem;
	}

	BSNode<T>* remove_max(BSNode<T>* n){
		if(n->right == nullptr){
			BSNode<T>* hijo = n->left;
			delete n;
			return hijo;
		}
		n->right = remove_max(n->right);
		return n;
	}

	void delete_cascade(BSNode<T>* n){
		if(n != nullptr){
			delete_cascade(n->left);
			delete_cascade(n->right);
			delete n;
		}
	}

	
    public:
	BSTree() : nelem(0), root(nullptr){}

        ~BSTree(){
		delete_cascade(root);
	}

	BSTree(const BSTree<T>&) = delete;
      	BSTree<T>& operator=(const BSTree<T>&) = delete;

	int size() const{
		return nelem;
	}

	T serach(T e) const{
		return search(root, e)->elem;
	}

	T operator[](T e) const{
		return search(e);
	}	

	void insert(T e){
		root = insert(root, e);
		nelem++;
	}

	void remove(T e){
		root = remove(root, e);
		nelem--;
	}

	friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst){
		bst.print_inorder(out, bst.root);
		return out;
	}
};

#endif
