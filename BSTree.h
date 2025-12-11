#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

using namespace std;
template <typename T> 
class BSTree {
    private:
        int nelem;
        BSNode<T>* root;
        BSNode<T>* search(BSNode<T>* n, T e) const{
            if(n == nullptr){
                throw runtime_error("Element not found.\n");
            }else if(n->elem < e){
                return search(n->right, e);
            }else if(n->elem > e){
                return search(n->left, e);
            }else{
                return n;
            }
        }

        BSNode<T>* insert(BSNode<T>* n, T e){
            if(n == nullptr){
                return new BSNode(e);
            }else if(n->elem == e){
                throw runtime_error("Duplicated Element.\n");
            }else if(n->elem < e){
                n->right = insert(n->right, e);
            }else{
                n->left = insert(n->left, e);
            }
            return n;
        }

        void print_inorder(ostream &out, BSNode<T>* n) const{
            if(n != nullptr){
                print_inorder(out, n->left);
                out << n->elem << " ";
                print_inorder(out, n->right);
            }
        }

        BSNode<T>* remove(BSNode<T>* n, T e){
            if(n == nullptr){
                throw runtime_error("Element not found.\n");
            }else if(n->elem < e){
                n->right = remove(n->right, e);
            }else if(n->elem > e){
                n->left = remove(n->left, e);
            }else{
                if(n->left != nullptr && n->right != nullptr){
                    n->elem = max(n->left);
                    n->left = remove_max(n->left);
                }else{
                    n = (n->left != nullptr) ? n->left : n->right;
                }
            }
            return n;
        }

        T max(BSNode<T>* n) const {
            if(n == nullptr){
                throw runtime_error("Element not found. \n");
            }else if(n->right != nullptr){
                return max(n->right);
            }else{
                return n->elem;
            }
        }

        BSNode<T>* remove_max(BSNode<T>* n){
            if(n->right == nullptr){
                return n->left;
            }else{
                n->right = remove_max(n->right);
                return n;
            }
        }

        void delete_cascade(BSNode<T>* n){
            if(n!=nullptr){
                delete_cascade(n->right);
                delete_cascade(n->left);
                delete n;
            }
        }

    public:
        BSTree(){
            this->nelem = 0;
            this->root = nullptr;
        }

        int size() const{
            return this->nelem;
        }

        ~BSTree(){
            delete_cascade(root);
        }

        T search(T e) const{
            return search(root, e)->elem;
        }

        T operator[](T e) const{
            return search(e);
        }

        void insert(T e){
            root = insert(root, e);
            nelem++;
        }
        
        friend ostream& operator<<(ostream &out, const BSTree<T> &bst){
            bst.print_inorder(out, bst.root);
            return out;
        }

        void remove(T e){
            root = remove(this->root, e);
            nelem--;
        }
};

#endif