
#ifndef BOUNDARY_CONDITION_FOLDERENUMERATORDUSTYGAS_H
#define BOUNDARY_CONDITION_FOLDERENUMERATORDUSTYGAS_H
/* Author : 
 * 
 */

#include "ArcGeoSim/Physics/Law2/Contribution/VariableFolder.h"

/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/

template<Law::ContainerKind::eType CK, Law::ItemKind::eType IK>
class FolderEnumeratorDustyGas
{
public:
  
  typedef Law::VariableFolder<CK,IK> Folder;
  
public:

  FolderEnumeratorDustyGas(const Arcane::Array<Folder*>& folders,
		  	  	       const Arcane::StringArray& names)
    : m_folders(folders)
	  , m_names(names)
    , m_index(0)
  {
    ARCANE_ASSERT((folders.size() == names.size()),("folder and names size different"));
  }

  FolderEnumeratorDustyGas(const FolderEnumeratorDustyGas& e)
    : m_folders(e.m_folders)
  	, m_names(e.m_names)
    , m_index(0) {}

  //! Vrai si la l'enumeration n'est pas terminee
  bool hasNext() const { return m_index != size(); }

  //! Incrementation
  void operator++() { m_index ++; }

  //! Acces aux entites
  const Folder& folder() const { return *(m_folders[m_index]); }

  Folder& folder() { return *(m_folders[m_index]); }

  Arcane::String name() const { return m_names[m_index]; }

  //! Nombre d'elements a enumerer
  Arcane::Integer size() const { return m_folders.size(); }

  //! Index courant
  Arcane::Integer index() const { return m_index; }

private:

  //! Liste des entites a enumerer
  const Arcane::Array<Folder*>& m_folders;

  //! Liste des noms
  const Arcane::StringArray& m_names;

  //! Index courant
  Arcane::Integer m_index;
};

/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/

#endif /* BOUNDARY_CONDITION_FOLDERENUMERATORDUSTYGAS_H */
